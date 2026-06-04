#pragma once

#include <iostream>

class MachineState{
public:
    double X() const{return x_;}//这个函数读数据，不修改对象
    void SetX(double v){x_=v;}//这个函数写数据，把v赋值给x_

    double Y() const{return y_;}
    void SetY(double v){y_=v;}

    double Z() const{return z_;}
    void SetZ(double v){z_=v;}

    //主轴
    bool SpindleOn() const{return spindle_on_;}
    void SetSpindle(bool on){spindle_on_=on;}

    //进给率
    double FeedRate() const{return feed_rate_;}
    void SetFeedRate(double f){feed_rate_=f;}

    void Print() const {
        std::cout << "(" << x_ << ", " << y_ << ", " << z_ << ") "
                  << "spindle=" << (spindle_on_ ? "ON" : "OFF")
                  << " feed=" << feed_rate_ << std::endl;
    }
private:
    double x_ = 0, y_ = 0, z_ = 0;
    bool spindle_on_ = false;
    double feed_rate_ = 0;
};
