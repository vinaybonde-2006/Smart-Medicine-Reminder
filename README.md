# Smart-Medicine-Reminder
A Arduiuno based Smart Medicine Reminder.

## Overview
The Smart Medicine Reminder System is an Arduino-based project developed using Wokwi simulation. It helps users remember their scheduled medicines through visual and audio alerts.

The system uses an RTC module to track time, an LCD to display information, LEDs to indicate medicine status, and a buzzer to provide reminders.

## Components Used
- Arduino board
- 16×2 I2C LCD
- DS1307 RTC module
- Buzzer
- Red LED
- Green LED
- Push button

## Key Features
- Real-time clock using the DS1307 RTC module.
- Three scheduled medicine reminders.
- Audio and visual alerts when medicine is due.
- Push-button confirmation after taking medicine.
- LCD status messages.
- Daily status reset at midnight.

## Medicine Schedule

| Reminder | Scheduled Time |
|----------|----------------|
|  Morning |    08:00 AM    |
| Afternoon|    04:00 PM    |
|   Night  |    06:26 PM    |

## Working Principle
1. The RTC module provides the current time.
2. The LCD displays the current time and medicine schedule.
3. When a scheduled reminder time arrives, the buzzer sounds and the red LED turns ON.
4. The user presses the push button after taking the medicine.
5. The buzzer stops, the green LED turns ON, and the LCD displays "Medicine Taken".
6. The medicine status resets daily at midnight.

## Software and Technologies
- Arduino programming (C/C++)
- Wokwi Simulation
- DS1307 RTC
- I2C LCD interface

## Simulation
The project was designed and tested using the Wokwi online simulator.

**Wokwi Project:**  
https://wokwi.com/projects/471511586897440769

## Future Scope
- Mobile application integration.
- Wi-Fi-based notifications.
- Multiple user profiles.
- Medication history tracking.
- Customizable medicine schedules.

## Project Status
Completed and tested as an academic simulation project.


**Developed as an academic project in Electronics and Telecommunication Engineering.**
