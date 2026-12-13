# 🤖 RoboGuard Autonomous Car

## 📘 A Self-Driving, Obstacle-Avoiding Robot Car, Designed, Simulated, and Tested

The purpose of this project was to learn how an embedded system senses the world and reacts to it safely. RoboGuard is a small autonomous robot car. It needs no one at the controls: it drives forward on its own, measures the distance ahead with an ultrasonic sensor, and when something is closer than 12 cm it stops, scans left and right with a servo, and turns toward the side with more room. A green LED shows the path is clear. A red LED and a buzzer show an obstacle.

The part I cared most about was the decision rule. A distance sensor never reads a clean number, so the question "is this an obstacle?" has to be exact at the edge. I wrote it as one small C function, tested it at the threshold, and used the same function in the simulation.

This was a team project for my Embedded Systems Design course (EET 3350) with Anjaelo Johnson and Sujal Anil Aher. It is a lab and simulation project, not a finished vehicle.

---

## ✅ Verification

| Check | Result |
|---|---|
| Obstacle decision unit test (11, 12, 13 cm) | **3/3 pass** (`gcc` with `-Wall -Wextra -pedantic`, no warnings) |
| Wokwi normal run at 50 cm | Green LED on, wheels drive, Serial Monitor prints `MOTORS: FORWARD` |
| Obstacle branch in firmware | Stop, red LED and buzzer, servo scan, turn toward the clearer side (written in `sketch.ino`) |
| Visual car simulator | Shows the same 12 cm rule with a top-down car, see `simulator/` |
| Bluetooth control and Start/Reset button | Part of the concept car only, not in the Wokwi simulation |

The 12 cm threshold uses a strict less-than comparison, so exactly 12 cm is **not** an obstacle. The Wokwi sensor can read a little off the slider value (a 12 cm setting reads about 11.9), so I tested the clear case at 13 cm.

---

## 🖼️ Concept Image

![RoboGuard concept image](assets/concept_image.png)

---

## 🧠 Skills I Developed

### **Embedded C**
- Writing the obstacle decision as a pure function, `bool obstacle_detected(float distance_cm)`, so it can be tested without hardware
- Choosing `<` instead of `<=` on purpose and proving the boundary with a test

### **Sensors & Actuators**
- Reading an HC-SR04 by timing the echo pulse and converting it to centimeters
- Driving a scanning servo and two stepper motors through A4988 drivers as stand-ins for wheels

### **Simulation & Debugging**
- Building and wiring the circuit in Wokwi, including a `diagram.json` that other people can open and run
- Using the Serial Monitor to see what the firmware decides (`Distance`, `MOTORS: FORWARD`, left and right scan readings)

### **Testing**
- Boundary testing at 11, 12, and 13 cm
- Noticing that the simulator's reading differs slightly from the slider and designing the demo around it

### **Teamwork & Documentation**
- Splitting the work across three people, writing the project description, and recording one team demonstration where everyone speaks

---

## ⚡ What I Built

- The obstacle decision function and its unit test
- An Arduino Uno firmware with a drive, stop, scan, and turn behavior
- A Wokwi circuit with an HC-SR04, LEDs, buzzer, scanning servo, and two stepper wheels
- A browser-based visual car simulator
- A project description, a labeled concept image, and a recorded team demonstration

### Behavior

```mermaid
stateDiagram-v2
    [*] --> Ready
    Ready --> Driving: Start
    Driving --> Obstacle: Distance below 12 cm
    Obstacle --> Driving: Scan done, turned toward clear side
    Driving --> Ready: Reset
    Obstacle --> Ready: Reset
```

| Part | Role | Arduino Uno pin |
|---|---|---|
| HC-SR04 ultrasonic sensor | Distance ahead | TRIG 7, ECHO 8 |
| Green LED | Path clear | 13 |
| Red LED | Obstacle | 12 |
| Buzzer | Obstacle alert | 11 |
| Servo | Scans the sensor left and right | 9 |
| Left wheel (stepper + A4988) | Drive and turn | STEP 2, DIR 3 |
| Right wheel (stepper + A4988) | Drive and turn | STEP 4, DIR 5 |

---

## 🛠️ Tech Stack

| Layer | Technology |
|---|---|
| Firmware | C/C++ for Arduino Uno |
| Simulation | Wokwi |
| Unit test | C11, `assert`, gcc |
| Visual simulator | HTML, CSS, JavaScript |
| Concept image | AI-generated image |

---

## 🚀 Run It

**Wokwi simulation:** https://wokwi.com/projects/482866438593157121

Open the link, press the green play button, and set the sensor distance. At 50 cm the green LED stays on and the wheels turn. Below 12 cm the car stops and the red LED and buzzer turn on.

**Unit test:**

```bash
git clone https://github.com/lucckkyyy/RoboGuard_Autonomous_Car.git
cd RoboGuard_Autonomous_Car

gcc -std=c11 -Wall -Wextra -pedantic src/obstacle_avoidance.c src/test_obstacle.c -Isrc -o test_obstacle
./test_obstacle
# Obstacle Detection Test PASSED
```

**Visual simulator:** open `simulator/index.html` in a browser.

**Demo video:** `video/RoboGuard_Team_Demo.mp4`

```
RoboGuard_Autonomous_Car/
  assets/      concept_image.png
  docs/        RoboGuard_Project_Description.docx
  firmware/    sketch.ino, diagram.json (Wokwi project files)
  src/         obstacle_avoidance.c, obstacle_avoidance.h, test_obstacle.c
  simulator/   index.html (visual car simulator)
  video/       RoboGuard_Team_Demo.mp4
```

---

## 🚀 The Learning Outcome

The main lesson was that the smallest piece of logic carries the most risk. Driving forward is easy. Deciding exactly when to stop is the part that has to be right, and it has to stay right when the sensor reading wobbles. Writing that decision as a tested function first, then reusing it in the firmware, made the edge cases clear before I ever pressed play in the simulator.

---

*Team: Aryan Rajguru, Anjaelo Johnson, Sujal Anil Aher*
*Author: Aryan Rajguru*
