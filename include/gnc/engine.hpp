#pragma once

constexpr double G0 = 9.80665; //[m/s²]

class Engine{
    public:
        Engine(double F_vac, double Isp_vac, double A_exit);
        ~Engine();

        void start();

        void stop();

        bool isIgnited() const ;

        double massFlow() const;

        double thrust();

        double isp();

    private:
        double F_vac; // in vacum [N]
        double Isp_vac; //ISP in vacum [s]
        double A_exit; //Surface of the engine [m²]
        double throttle; //From 0.0 (closed) to 1.0 (full open)
        bool ignited;
};