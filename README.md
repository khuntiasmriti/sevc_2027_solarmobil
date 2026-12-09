# sevc_2027

---

The following code is for the boards used in SEVC 2027 held in Chennai during late February. The boards involved in the Car are as follows:
1. STM32H7350DBK
2. STM32G4491RET6
3. ESP32-S3
   
---

Function of each board

1. STM32H7350DBK:
   This acts as the dashboard view for the driver and the main bus which recieves data from G4 and Motor controller over a three node CAN bus. Apart from recieving data, it further transmits data to ESP32-S3 under the UART protocol so as to form a location where data can be recieved by the members of the Strategy team. Beyond this, they work on the data retrived and help the driver with telemetry. The data is recieved and sent in its raw hexadecimal form. Another important aspect of the H7 is the front end display it has. We use, touchGFX to design the view for the driver.
2. STM32G4491RET6:
   This acts as a pathway between the BMS and the H7. We also use this for the storing of excessive data in the form of a microSD card.
3. ESP32-S3:
   This acts as the main reason why the strategy team will recieve any data. There are two sensors connected to it, beyond the H7 through UART.
   i. LO-RA module
   ii. IMU sensor
