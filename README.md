# Real-Time PID Mechanism Control ⚙️

*Read this in [Turkish (Türkçe)](README.tr.md)*

This repository contains the complete hardware design, control algorithms, and user interface for a **Real-Time Model-Based Control** project. It demonstrates the seamless integration of a custom 3D-designed four-bar linkage mechanism with advanced MATLAB/Simulink PID control and a real-time GUI.

<img src="photos/Four_Bar_Mechanism_Hardware.png" width="500" alt="Four-bar mechanism and the MATLAB interface">

## 🌟 Key Features

* **Model-Based Design (MBD):** A closed-loop PID control system designed entirely within **MATLAB Simulink**, compiled and flashed directly to the hardware using Embedded Coder.
* **Real-Time UI Monitoring:** A **MATLAB App Designer** graphical interface (`RealTime_Control_GUI.mlapp`) that communicates with the hardware in real-time. It features a digital twin visualization (plotting mechanism kinematics dynamically) and live PID tuning.
* **Custom 3D Mechanical Design:** A multi-link mechanism (crank, rocker, and mounts) fully designed in **Autodesk Inventor** and 3D printed.
* **Precise Hardware Integration:** Utilizes high-precision encoders and a dedicated motor driver for accurate position tracking and real-time response.

## 🛠️ System Architecture

### 1. Mechanical Design (`CAD_Models`)
* Designed a custom four-bar linkage (A-arm, B-arm, C-arm).
* Custom-designed mounts (`MotorTutucu`, `PinTutucu`) to hold the Pololu 37D Gearmotor and 608ZZ bearings securely.
* The system kinematics and physical limits (rocker angle limits: 104° to 147°) are mathematically mapped to prevent structural failure.

### 2. Control System (`Simulink_Model`)
* **Simulink_PID_Controller.slx:** The core engine. It reads raw encoder pulses, applies proportional-integral-derivative (PID) corrections, and outputs PWM signals to the motor driver.
* Runs in `Fixed-step` continuous mode (`ode3`) at a `0.01s` sample rate to ensure deterministic real-time hardware execution.

### 3. User Interface (`MATLAB_App`)
* **Live Telemetry:** Monitors current motor angle, error rate, and component angles (`theta2`, `theta4`).
* **Digital Twin Visualization:** Uses mathematical solvers (`fsolve`) to calculate and draw the real-time position of the four-bar mechanism on a UI Axes graph based on live hardware data.

## 🚀 Setup & Execution

1. **Hardware:** Connect the Pololu 37D motor, encoder pins, and motor driver according to the specifications in the `Documentation` folder.
2. **Flash Control Model:** Open `Simulink_PID_Controller.slx` in MATLAB. Build and deploy the model directly to the target hardware via the Simulink Hardware Support Package.
3. **Run Interface:** Open `RealTime_Control_GUI.mlapp` in MATLAB App Designer and click *Run*. Specify the active COM port to begin real-time control and monitoring.
