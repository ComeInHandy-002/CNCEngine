#include "GCodeParser.h"
#include "Commands.h"
#include <algorithm>  // std::transform
#include <limits>
#include <cctype>     // std::toupper
#include <cmath>      // std::isnan
#include <iostream>   // std::cerr
#include <string>


namespace {


    std::string Trim(const std::string& s) {
        size_t start = s.find_first_not_of(" \t\r\n\xEF\xBB\xBF");
        if (start == std::string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    std::string ToUpper(std::string s) {
        for (char& c : s) c =
    static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return s;
    }

} // namespace
/*用了匿名 namespace {} 把它们限制在当前 .cpp
  文件内，外部链接不到。这比 C 的 static 函数更符合 C++ 惯例。*/

std::unique_ptr<GCommand> GCodeParser::Parse(const
  std::string& line) {
      // 1. Trim
      std::string s = Trim(line);

      // 去 BOM（UTF-8 文件头）
      if (s.size() >= 3 &&
          static_cast<unsigned char>(s[0]) == 0xEF &&
          static_cast<unsigned char>(s[1]) == 0xBB &&
          static_cast<unsigned char>(s[2]) == 0xBF) {
          s = s.substr(3);
      }

      if (s.empty() || s[0] == ';' || s[0] == '(')
          return nullptr;

      // 2. 提取指令码：跳过空白 → 读字母 → 读数字
      size_t i = 0;
      while (i < s.size() && s[i] == ' ') ++i;
      if (i >= s.size()) return nullptr;

      size_t codeStart = i;
      if (std::isalpha(static_cast<unsigned char>(s[i]))) ++i;
      while (i < s.size() && std::isdigit(static_cast<unsigned
  char>(s[i]))) ++i;
      std::string code = ToUpper(s.substr(codeStart, i -
  codeStart));

      // 3. 按 [字母][数字] 扫描余下部分（兼容 G00X10Y20 和 G00X10 Y20 两种格式）
      double x = std::numeric_limits<double>::quiet_NaN();
      double y = std::numeric_limits<double>::quiet_NaN();
      double z = std::numeric_limits<double>::quiet_NaN();
      double f = std::numeric_limits<double>::quiet_NaN();

      while (i < s.size()) {
          while (i < s.size() && s[i] == ' ') ++i;   //跳过空白
          if (i >= s.size()) break;

          char key = static_cast<char>(std::toupper(
              static_cast<unsigned char>(s[i])));
          if (key < 'A' || key > 'Z') { ++i; continue; }
          ++i;  // 跳过字母

          size_t valStart = i;
          while (i < s.size() &&
  (std::isdigit(static_cast<unsigned char>(s[i]))
                 || s[i] == '.' || s[i] == '-' || s[i] == '+'))
  ++i;

          if (i > valStart) {
              double value = std::stod(s.substr(valStart, i -
  valStart));
              switch (key) {
                  case 'X': x = value; break;
                  case 'Y': y = value; break;
                  case 'Z': z = value; break;
                  case 'F': f = value; break;
              }
          }
      }

      // 4. 匹配指令码构造对象
      if (code == "G00")
          return std::make_unique<G00Command>(x, y, z);
      if (code == "G01")
          return std::make_unique<G01Command>(x, y, z, f);
      if (code == "M03")
          return std::make_unique<M03Command>();
      if (code == "M05")
          return std::make_unique<M05Command>();

      std::cerr << "[Parser] Unknown G-code: " << line <<
  std::endl;
      return nullptr;
  }