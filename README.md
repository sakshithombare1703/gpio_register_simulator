# 🔧 GPIO Register Simulator

A lightweight **8-bit GPIO Register Simulator written in C**, designed to practice the low-level programming concepts commonly used in embedded systems.

This project simulates a hardware register in software and provides operations for manipulating individual bits and groups of bits using **bitwise operators, masks, and shifts**.

The main objective of this project was to strengthen my understanding of **register-level programming and bit manipulation in C** before moving toward actual microcontroller peripherals.

---

## 🎯 Project Objective

In embedded systems, microcontrollers contain hardware registers that control peripherals such as:

* GPIO
* Timers
* UART
* SPI
* I²C
* ADC
* Interrupt controllers

These registers are generally made up of individual bits or groups of bits called **bit fields**.

This project simulates an 8-bit GPIO register and allows the user to manipulate those bits through a menu-driven C program.

The project focuses on understanding **how register-level operations work internally**, rather than simply using high-level abstractions.

---

## 🧠 Concepts Practiced

This project helped me practice:

* Bitwise AND (`&`)
* Bitwise OR (`|`)
* Bitwise XOR (`^`)
* Bitwise NOT (`~`)
* Left shift (`<<`)
* Right shift (`>>`)
* Bit masking
* Bit extraction
* Bit setting and clearing
* Bit toggling
* Bit-field manipulation
* Register reset operations
* `uint8_t` and fixed-width integer types
* Modular C programming
* Input validation
* Git and GitHub workflow

---

## ⚙️ Register Representation

The simulated GPIO register is represented using:

```c
uint8_t GPIO_REGISTER = 0;
```

Since `uint8_t` contains exactly 8 bits, the simulated register has the following structure:

```text
Bit:       7 6 5 4 3 2 1 0
           ────────────────
GPIO:      0 0 0 0 0 0 0 0
```

Each bit can independently represent a GPIO configuration or state.

For example:

```text
GPIO_REGISTER = 10110110
```

means:

```text
Bit 7 = 1
Bit 6 = 0
Bit 5 = 1
Bit 4 = 1
Bit 3 = 0
Bit 2 = 1
Bit 1 = 1
Bit 0 = 0
```

---

# 🚀 Features

## 1. Set a Bit

Sets a selected bit to `1`.

Operation:

```c
GPIO_REGISTER |= (1 << bit);
```

Example:

```text
Before: 10010010
Set bit 2

After:  10010110
```

### Concept

A mask containing a `1` at the required position is ORed with the register.

Since:

```text
0 OR 1 = 1
1 OR 1 = 1
```

the selected bit becomes `1`, while the other bits remain unchanged.

---

## 2. Clear a Bit

Clears a selected bit to `0`.

Operation:

```c
GPIO_REGISTER &= ~(1 << bit);
```

Example:

```text
Before: 10110110
Clear bit 4

After:  10010110
```

### Concept

The mask is inverted using `~`.

For example:

```text
1 << 4

00010000
```

After NOT:

```text
11101111
```

ANDing the register with this mask clears only bit 4.

---

## 3. Toggle a Bit

Changes:

```text
0 → 1
1 → 0
```

Operation:

```c
GPIO_REGISTER ^= (1 << bit);
```

Example:

```text
Before: 10110110
Toggle bit 2

After:  10110010
```

### Concept

XOR has the useful property:

```text
0 XOR 1 = 1
1 XOR 1 = 0
```

Therefore, applying a `1` mask toggles the selected bit.

---

## 4. Read a Bit

Reads the value of a specific bit.

Operation:

```c
int value = (GPIO_REGISTER >> bit) & 1;
```

### How it works

Suppose:

```text
GPIO_REGISTER = 10110110
```

and we want to read bit 4.

First shift:

```text
10110110 >> 4
```

Result:

```text
00001011
```

Then:

```text
00001011
       &
00000001
─────────
00000001
```

Therefore:

```text
Bit 4 = 1
```

This technique is commonly used when reading individual status or control bits from registers.

---

# 5. Read a Bit Field

A bit field is a group of consecutive bits within a register.

For example:

```text
Bit:       7 6 5 4 3 2 1 0
           ────────────────
Register:  1 0 1 1 0 1 1 0
                 ↑──────↑
                 Field
```

The program allows the user to specify:

```text
Starting bit
Field width
```

A mask is generated using:

```c
int mask = ((1 << width) - 1) << start_bit;
```

Then the field is extracted using:

```c
int value = (GPIO_REGISTER & mask) >> start_bit;
```

### Example

Suppose:

```text
Register = 00110110
Start bit = 1
Width = 4
```

The mask becomes:

```text
00011110
```

After masking and shifting, the selected field can be obtained as an independent value.

This is an important technique for reading hardware register fields such as:

```text
MODE
STATUS
PRESCALER
CONTROL
CONFIGURATION
```

---

# 6. Write a Bit Field

Writing a bit field is slightly more involved because the existing field must first be cleared before inserting the new value.

The process is:

```text
Create mask
     ↓
Clear selected field
     ↓
Shift new value
     ↓
Insert new value
```

The mask is generated using:

```c
int mask = ((1 << width) - 1) << start_bit;
```

The existing field is cleared:

```c
GPIO_REGISTER &= ~mask;
```

The new value is positioned:

```c
new_value << start_bit
```

Finally, it is inserted:

```c
GPIO_REGISTER |= (new_value << start_bit);
```

### Example

Suppose:

```text
Register  = 10110110
Start bit = 2
Width     = 3
New value = 3
```

The new value is:

```text
3 = 011
```

After positioning it at bit 2:

```text
00001100
```

The selected field is cleared and the new value is inserted.

Final register:

```text
10101110
```

This operation closely resembles how individual configuration fields are modified in actual microcontroller registers.

---

# 7. Reset Register

The simulated register can be reset using:

```c
GPIO_REGISTER = 0;
```

Result:

```text
Before: 10101110
After:  00000000
```

In an actual microcontroller, the reset value of a hardware register is defined by the device's datasheet/reference manual.

For this simulator, zero is used as the defined reset state.

---

# 🛡️ Input Validation

The program validates user input before performing register operations.

### Bit position

Valid bit positions are:

```text
0 → 7
```

### Field width

The selected field must remain inside the 8-bit register.

For example:

```text
start_bit + width <= 8
```

### New field value

The new value must fit inside the selected number of bits.

The validation uses:

```c
new_value < (1 << width)
```

For example, with:

```text
width = 3
```

the field can represent:

```text
000 → 111
```

or:

```text
0 → 7
```

This prevents values that cannot be represented by the selected field.

---

# 🖥️ Program Flow

The simulator uses a menu-driven interface:

```text
             Start
               │
               ▼
       Initialize Register
               │
               ▼
        Display Register
               │
               ▼
          Display Menu
               │
       ┌───────┴────────┐
       │                │
       ▼                ▼
 Single Bit        Bit Field
 Operations        Operations
       │                │
       └───────┬────────┘
               ▼
          Reset / Exit
```

Available operations:

```text
1. Set Bit
2. Clear Bit
3. Toggle Bit
4. Read Bit
5. Read Bit Field
6. Write Bit Field
7. Reset Register
8. Exit
```

---

# 🧪 Example Session

Example starting register:

```text
178
```

which is:

```text
Binary : 10110010
Hex    : 0xB2
```

The user can then perform operations such as:

```text
Set bit 2

10110010
   ↓
10110110
```

Then:

```text
Toggle bit 4

10110110
   ↓
10010110
```

Then read a selected bit or field.

Finally:

```text
Reset register

10010110
   ↓
00000000
```

---

# 🛠️ Technologies Used

* **Language:** C
* **Compiler:** GCC
* **Standard:** C11
* **Development Environment:** Visual Studio Code
* **Version Control:** Git
* **Repository:** GitHub

---

# ▶️ How to Compile

Clone the repository:

```bash
git clone https://github.com/sakshithombare1703/gpio_register_simulator.git
```

Navigate into the project:

```bash
cd gpio_register_simulator
```

Compile:

```bash
gcc -Wall -Wextra -std=c11 gpio_register_simulator.c -o gpio_simulator
```

Run on Windows:

```powershell
.\gpio_simulator.exe
```

---

# 📁 Project Structure

```text
gpio_register_simulator/
│
├── gpio_register_simulator.c
└── README.md
```

---

# 📌 Why I Built This Project

As an aspiring **Embedded Systems Engineer**, I wanted to move beyond learning C syntax and start understanding how software interacts with hardware at a lower level.

Bit manipulation is fundamental to embedded programming because microcontrollers frequently expose hardware configuration through registers and bit fields.

This project was built to strengthen that foundation before moving toward actual microcontroller programming and peripheral control.

The goal was not just to learn individual operators, but to understand how they combine to perform realistic register-level operations.

---

# 📚 Key Learning Outcome

The most important takeaway from this project was understanding that a register can be treated as a collection of independent configuration bits and fields.

For example:

```text
Register
┌───┬───┬───┬───┬───┬───┬───┬───┐
│ 7 │ 6 │ 5 │ 4 │ 3 │ 2 │ 1 │ 0 │
└───┴───┴───┴───┴───┴───┴───┴───┘
```

Instead of changing the entire register, we can precisely modify only the bits we need.

This is the foundation of **register-level embedded programming**.

---

# 🔮 Future Improvements

Possible future extensions include:

* Hexadecimal input for register initialization
* More robust user-input handling
* Named register fields
* Multiple simulated registers
* GPIO direction register simulation
* GPIO input/output register simulation
* Simulated GPIO pins
* Register documentation similar to a microcontroller datasheet
* Unit tests for individual bit operations
* Simulation of common microcontroller GPIO configuration patterns

The long-term goal is to move from a software-only register simulator toward **real microcontroller GPIO programming**.

---

# 👨‍💻 Author

**Sakshi Thombare**

Aspiring Embedded Systems Engineer

Interested in:

* Embedded C
* Microcontrollers
* Digital Electronics
* Hardware–Software Interaction
* Register-Level Programming
* Embedded Systems Development

---

## ⭐ Project Status

**Completed — v1.0**

This project represents one of the foundational projects in my journey toward embedded systems engineering.
