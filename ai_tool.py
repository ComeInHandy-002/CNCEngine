import os
import sys
import subprocess
import requests

# 从 .env 文件自动加载（无需手动设环境变量）
def _load_env(path=".env"):
    if os.path.isfile(path):
        with open(path) as f:
            for line in f:
                line = line.strip()
                if line and not line.startswith("#") and "=" in line:
                    k, v = line.split("=", 1)
                    os.environ.setdefault(k.strip(), v.strip())

_load_env()
DEEPSEEK_API_KEY = os.environ.get("DEEPSEEK_API_KEY", "")
DEEPSEEK_API_URL = "https://api.deepseek.com/v1/chat/completions"

SYSTEM_PROMPT = (
    "你是一个 G-code 生成助手。用户用自然语言描述加工需求。\n"
    "你只输出合法的 G-code 代码，每行一条指令，不要任何解释。\n"
    "支持指令: G00(快移), G01(直线插补,必须带F进给率), M03(主轴开), M05(主轴关)。\n"
    "所有坐标单位是毫米。\n"
    "示例：用户说要10mm正方形 →\nG00 X0 Y0\nG01 X10 Y0 F100\nG01 X10 Y10 F100\nG01 X0 Y10 F100\nG01 X0 Y0 F100"
)


def nlp_to_gcode(text: str, use_ai: bool = True) -> str:
    if not use_ai:
        return _mock_nlp_to_gcode(text)
    try:
        resp = requests.post(
            DEEPSEEK_API_URL,
            headers={
                "Authorization": f"Bearer {DEEPSEEK_API_KEY}",
                "Content-Type": "application/json",
            },
            json={
                "model": "deepseek-chat",
                "messages": [
                    {"role": "system", "content": SYSTEM_PROMPT},
                    {"role": "user", "content": text},
                ],
                "temperature": 0.1,
            },
            timeout=30,
        )
        resp.raise_for_status()
        gcode = resp.json()["choices"][0]["message"]["content"].strip()
        gcode = gcode.replace("```gcode", "").replace("```", "").strip()
        return gcode
    except Exception as e:
        print(f"[AI] API call failed: {e}", file=sys.stderr)
        print("[AI] Falling back to mock...", file=sys.stderr)
        return _mock_nlp_to_gcode(text)


def _mock_nlp_to_gcode(text: str) -> str:
    text = text.lower()
    if "正方形" in text or "square" in text:
        return (
            "G00 X0 Y0\n"
            "G01 X10 Y0 F100\nG01 X10 Y10 F100\n"
            "G01 X0 Y10 F100\nG01 X0 Y0 F100"
        )
    if "三角形" in text or "triangle" in text:
        return (
            "G00 X0 Y0\n"
            "G01 X10 Y0 F100\nG01 X5 Y8.66 F100\n"
            "G01 X0 Y0 F100"
        )
    if "主轴启动" in text or "spindle on" in text:
        return "M03"
    if "主轴停止" in text or "spindle off" in text:
        return "M05"
    return "G00 X0 Y0"


def start_engine(engine_path: str):
    """启动 C++ 引擎并保持常驻"""
    return subprocess.Popen(
        [engine_path],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        bufsize=1,  # 行缓冲
    )


def send_gcode(proc, gcode: str) -> str:
    """向引擎发送 G-code，返回最终状态"""
    output = ""
    for line in gcode.strip().split("\n"):
        line = line.strip()
        if not line:
            continue
        proc.stdin.write(line + "\n")
        proc.stdin.flush()
        # 读取引擎返回的状态行
        output = proc.stdout.readline().strip()
    return output


def stop_engine(proc):
    proc.stdin.close()
    proc.terminate()
    proc.wait()


if __name__ == "__main__":
    engine_exe = "cmake-build-debug/CNCEngine.exe"
    proc = start_engine(engine_exe)

    print("CNCEngine AI REPL — 输入加工描述，输入 quit 退出\n")
    try:
        while True:
            user_input = input("> ")
            if user_input.lower() in ("quit", "exit", "q"):
                break
            if not user_input.strip():
                continue

            gcode = nlp_to_gcode(user_input)
            print(f"[AI] Generated G-code:\n{gcode}\n")
            result = send_gcode(proc, gcode)
            print(f"[State] {result}\n")
    finally:
        stop_engine(proc)
        print("Engine stopped.")