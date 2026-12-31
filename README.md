# Small Neural Network That Imitates Drone PID Control

[English](#english) | [한국어](#한국어)

## English

**Tech stack:** ESP32 (Arduino C++, FreeRTOS) · Google Colab · Python · TensorFlow

Sensor readings and control values were recorded while an ESP32 drone flew under PID control, and a small neural network was trained to produce the same control values. This was hands-on work in an autonomous drone course (July 2026).

### Overview

| Item | Details |
|---|---|
| Data | 2,800 samples recorded in flight |
| 6 inputs | Accelerometer X, Y, Z and gyroscope X, Y, Z (raw MPU6050 values) |
| 3 outputs | Roll, pitch and yaw balance control values |
| Network | 6 → 16 → 16 → 3, ReLU, 435 weights and biases |
| Training | TensorFlow, 2,240 samples, 600 epochs |
| Export | Weights printed as C arrays for the ESP32 |

### Result

With the saved weights, the mean squared error over all 2,800 samples is 446, about 5% of the variance of the control values (9,654).

### Limitations and what to fix

- This error includes the data used for training. The notebook has no evaluation on held-out data.
- The data-splitting cell was run more than once, so the saved output shows 0 test samples. Run the cells once each, from top to bottom.
- `X_train` (inputs divided by 32768) was created, but training used the unscaled `x_train`. To feed scaled inputs on the ESP32, the network must be retrained the same way.
- The weights in `esp32/drone_std_auto_dnn_WH/model_data.cpp` are not the ones trained in this notebook. The flight code divides inputs by 32768, so the notebook weights cannot simply be pasted in.
- In the PID code, the integral terms (`ResX`, `ResY`, `ResZ`) are not `static` and reset on every loop, so it behaves almost like PD control.

### Files

- `train.ipynb`: training and weight export
- `drone_test1.py`: training data (`I` inputs, `T` outputs)
- `esp32/drone_std_auto/`: PID balance control and automatic flight sequence
- `esp32/drone_std_auto_data_collection/`: records sensor and control values in flight and prints them over serial
- `esp32/drone_std_auto_dnn_WH/`: flight code that uses the neural network instead of PID (ArduinoEigen)

---

## 한국어

**드론 PID 제어를 따라 하는 소형 신경망**

ESP32 드론이 PID 제어로 비행할 때의 센서 값과 제어값을 모아, 같은 제어값을 내는 신경망을 학습한 기록입니다. 자율주행 드론 교육(2026.07)에서 실습했습니다.

### 내용

| 항목 | 내용 |
|---|---|
| 데이터 | 비행 중 모은 샘플 2,800개 |
| 입력 6개 | 가속도 X·Y·Z, 자이로 X·Y·Z (MPU6050 원시값) |
| 출력 3개 | Roll, Pitch, Yaw 균형 제어값 |
| 신경망 | 6 → 16 → 16 → 3, ReLU, 가중치와 편향 435개 |
| 학습 | TensorFlow, 2,240개로 600번 반복 |
| 내보내기 | 가중치를 ESP32용 C 배열로 출력 |

### 결과

저장된 가중치로 전체 2,800개를 계산하면 평균제곱오차는 446입니다. 제어값의 분산(9,654)의 약 5%입니다.

### 한계와 고칠 점

- 이 오차에는 학습에 쓴 데이터가 포함되어 있습니다. 노트북에 따로 떼어 둔 데이터로 평가한 결과는 없습니다.
- 데이터를 나누는 칸을 다시 실행해, 저장된 출력에는 시험 데이터가 0개로 나옵니다. 위에서부터 한 번씩 실행해야 합니다.
- 입력을 32768로 나눈 `X_train`을 만들었지만 학습에는 나누지 않은 `x_train`을 썼습니다. ESP32에서 입력을 나눠 넣으려면 학습도 같은 방식으로 다시 해야 합니다.
- `esp32/drone_std_auto_dnn_WH/model_data.cpp`의 가중치는 이 노트북에서 학습한 값이 아닙니다. 비행 코드는 입력을 32768로 나누므로 노트북 가중치를 그대로 붙여 넣을 수 없습니다.
- PID 코드의 적분값(`ResX`, `ResY`, `ResZ`)은 `static`이 아니어서 반복할 때마다 초기화됩니다. 그래서 거의 PD 제어처럼 동작합니다.

### 파일

- `train.ipynb`: 학습과 가중치 내보내기
- `drone_test1.py`: 학습 데이터 (`I` 입력, `T` 출력)
- `esp32/drone_std_auto/`: PID 균형 제어와 자동 비행
- `esp32/drone_std_auto_data_collection/`: 비행 중 센서 값과 제어값을 모아 시리얼로 출력
- `esp32/drone_std_auto_dnn_WH/`: PID 대신 신경망으로 제어하는 비행 코드 (ArduinoEigen)
