# 🔐 AVR Rolling Code Lock - Advanced Assembly Security System

A professional-grade, low-level security system implemented in **AVR Assembly** for the **ATmega328P**. This project features a **Rolling Code algorithm (LFSR + entropy randomization)**, a **9's Complement Recovery system**, and a **Hardware-Triggered Factory Reset**.

## 📊 System Logic Flow

The updated flowchart now includes the System Wipe logic triggered by the `*` key.

```mermaid
graph TD
    %% Define Styles
    classDef startEnd fill:#2E5A88,stroke:#90CAF9,stroke-width:2px,color:#fff;
    classDef process fill:#4A3B52,stroke:#CE93D8,stroke-width:1px,color:#fff;
    classDef decision fill:#544B29,stroke:#FFF59D,stroke-width:2px,color:#fff;
    classDef danger fill:#663333,stroke:#EF9A9A,stroke-width:2px,color:#fff;

    Start((Power On)) --> Init[Initialize Ports, LCD & EEPROM]
    Init --> LockCheck{Stored Failures >= 2?}
    LockCheck -- No --> Standby[STATE_STANDBY: Display Blank]
    LockCheck -- Yes --> Deadlock
    
    Standby --> KeyScan{Key Pressed?}
    
    KeyScan -- # --> DisplayCode[LCD: 'CODE:' & Show Current Code]
    KeyScan -- * --> Wipe[SYSTEM_WIPE: LCD 'WIPE:' & Enter Current Code]
    
    Wipe --> WipeCheck{Code Correct?}
    WipeCheck -- No --> Error
    WipeCheck -- Yes --> EraseEEPROM[Overwriting EEPROM with 0xFF]
    EraseEEPROM --> Signal[LCD 'WIPED' & System Halt, Lock Stays Closed]

    DisplayCode --> Input[GET_INPUT_STRING: Enter 4 digits]
    Input --> Validate{Validate Rolling Code}

    Validate -- Match --> Unlock[UNLOCK_SYSTEM: Solenoid ON]
    Unlock --> UpdateSeed[LFSR Update & Save new Seed]
    UpdateSeed --> Delay[Display 'NEXT' Code & Wait]
    Delay --> Standby

    Validate -- No Match --> Error[HANDLE_FAILURE: Beep & Red LED]
    Error --> FailCount{Failures >= 2?}
    
    FailCount -- No --> Standby
    FailCount -- Yes --> Deadlock[STATE_DEADLOCK: LCD 'LOCK: XY']

    Deadlock --> RecoveryInput[User enters 9's Complement]
    RecoveryInput --> RecoveryCheck{Check Math}
    
    RecoveryCheck -- Correct --> ResetFail[Reset Fail Counter]
    ResetFail --> Standby
    
    RecoveryCheck -- Incorrect --> Lockout[Display '?' & Delay]
    Lockout --> Deadlock

    %% Apply Styles
    class Start,Standby startEnd;
    class Validate,FailCount,RecoveryCheck,KeyScan,WipeCheck,LockCheck decision;
    class Deadlock,Error,Lockout,Wipe,EraseEEPROM danger;
```

## ✨ Key Features
* **Rolling Code Logic:** Uses a 16-bit LFSR to generate a unique 4-digit code after every successful entry.
* **System Wipe (Factory Reset):** Pressing the `*` key and entering the current code clears the stored seed in EEPROM, resetting the system to its default state on the next boot.
* **Entropy Injection:** Samples hardware timer `TCNT0` during user interaction to ensure pseudo-random unpredictability.
* **EEPROM Persistence:** Saves the current code and the failed attempt count, so a power cycle does not clear a lockout.
* **9's Complement Deadlock:** A secure challenge-response system to prevent brute-force attacks.

### 🛠️ Technical Specifications

* **Core:** 8-bit AVR RISC Architecture (**ATmega328P**).
* **Clock Speed:** 16 MHz 
* **Language:** AVR Assembly 
* **Logic Supply:** 5V DC 
* **Actuator Supply:** 12V DC 

| Peripheral | Port/Pin | Function |
| :--- | :--- | :--- |
| **MCU** | ATmega328P | Main Controller |
| **LCD Data** | PD4 - PD7 | 4-Bit Data Bus |
| **Keypad Rows** | PB0 - PB3 | Row Scanning (Outputs) |
| **Keypad Cols** | PC0 - PC2 | Column Detection (Inputs) |
| **Solenoid** | PC5 | Lock Actuator |
| **Buzzer** | PD2 | Audio Feedback |
| **Error LED** | PC4 | Visual Alarm Indicator |

## 🕹️ Operation Guide

### **1. Standard Entry**
* Press `#` to begin. Enter the 4-digit passcode.
* **Success:** Solenoid triggers and the next code is generated and shown in the screen for 1-2 seconds.

### **2. Deadlock Recovery**
* If locked out (`LOCK: XY`), calculate the **9's Complement** of both digits displayed in the screen and then press '#' (e.g., if `27`, enter `72#`). These two digits are sampled from the hardware timer and are not related to the current code.

### **3. System Wipe (Factory Reset)**
* Press `*` while in Standby. The LCD will display **"WIPE:"**.
* Enter the current 4-digit code. A wrong code counts as a failed attempt.
* The EEPROM will be cleared and the LCD will display **"WIPED"**. The lock stays closed.
* **Note:** You must power-cycle the device after a wipe to restart with the default seed (`1234`).




