# smart_night_light

## Concept:
This product is for people who often wake up at night. Once the user's eyes have adjusted to the dark, turning on a normal light can be uncomfortable. The smart night light offers a softer alternative; a dim, warm light.
The LDR checks that the room is dark, while the ultrasonic distance sensor detects someone nearby. The light automatically turns on when BOTH conditions are met and gradually fades off when the person moves away.
The brightness and color can be adjusted using the joystick or dashboard, with the joystick for quick adjustments. The joystick also has a button to keep the light on while the room is dark.
The dashboard allows the user to adjust the light sensitivity, monitor live sensor readings and view statistics including; the number of times the light has turned on, total time in darkness and total lamp usage. The statistics help identify night-term patterns.


## Chosen Tier: Tier 2
I chose tier 2 since I wanted to make the night light more interactive and give the user more control over the lamp.

### Tier 1 Checklist:
- [x] Clear product concept
- [x] At least two different sensors
- [x] At least one output
- [x] Serial communication from Arduino to Node-RED
- [x] Regex validation
- [x] Invalid messages are ignored
- [x] Live sensor readings
- [x] At least one gauge
- [x] At least one chart
- [x] At least two live statistics
- [x] Threshold notification
- [x] Raw and converted analog readings
- [x] Arduino code with functions and comments

### Tier 2 Checklist:

- [x] At least three input components
- [x] Component not used in class (joystick)
- [x] Two-way serial communication
- [x] At least two dashboard controls
- [x] Adjustable darkness threshold
- [x] Advanced live statistics
- [x] Statistics reset button
- [x] Two dashboard tabs
- [x] Custom HTML and CSS
- [x] Custom dashboard styling


## Live Statistics
The dashboard displays:
- **Average Light**: Calculates the average of the last 50 light readings
- **Minimum Light**: Shows the lowest light reading out of the last 50 readings
- **Maximum Light**: Shows the highest light reading out of the last 50 readings
- **Times Activated**: Counts how many times the night light turned on. Gives the user an idea of how often the lamp is used, however, it doesn't count individual nighttime trips
- **Total Time in Darkness**: Counts how long the room has been considered dark
- **Total Lamp Usage**: Counts how long the LED has been on

The LDR gives raw analog reading between 0 and 1023. I made another section where the value is converted into a percentage so it is easier for the viewer to understand the room's light level.
[Light % = (LDR reading / 1023) x 100]
Eg. 512 gives around 50%

These statistics help the user understand the lighting conditions in their room and how often the night light is being used.


## How to run
### Hardware needed
- Arduino Uno
- LDR (Light Dependent Resistor)
- HC-SR04 ultrasonic distance sensor
- RGB LED
- Joystick module
- Breadboard
- Resistors
- Jumper wires
- USB cable

### Software needed
- Arduino IDE
- Node.js
- Node-Red

### Extra Node-Red packages
- node-red-dashboard
- node-red-node-serialport

### Setup instructions
1. Connect all the components according to the wiring diagram
2. Connect the Arduino to the computer using a USB cable
3. Open the Arduino sketch in Arduino IDE
4. Select Arduino Uno and the correct COM port
5. Upload the code to the Arduino
6. Close the Arduino Serial Monitor
7. Open Command Prompt and type node-red
8. Open http://localhost:1880 in a browser
9. Install the required Node-RED packages through Manage Palette if they are not already installed
10. Import the flows.json file from the node-red folder
11. Make sure the serial port is correct (COM5 on my computer)
12. Set the baud rate to 19200
13. Click Deploy
14. Open http://localhost:1880/ui to access the dashboard

### How to use
The night light turns on automatically when the room is dark and if someone is detected within 30cm of the distance sensor.

- Move the joystick up or down to change the brightness
- Move the joystick left or right to change the color
- Press the joystick button to enable or disable Stay On Mode
- Use the dashboard to adjust the brightness, color and light sensitivity
- Open the Statistics & History tab to view the statistics and sensor history
- Press Reset Statistics to reset the three usage statistics

### Serial Communication

Arduino sends sensor readings, LED settings, the darkness threshold and timestamps to Node-RED. 
Node-RED uses regex to check the format of the messages and checks whether the values are valid.

Node-RED also sends commands back to Arduino when the user changes a setting on the dashboard.

- `B:100` - Changes the brightness to 100.
- `C:2` - Changes the colour to blue.
- `T:300` - Changes the darkness threshold to 300.

Arduino checks whether the commands are valid before changing the settings.

Both Arduino and Node-RED use a baud rate of 19200.


## Process & reflection
I got the inspiration for this project from a friend who has RGB lights in his hallway. Since not much natural light gets into the hallway, the lights automatically fade on whenever someone approaches. I found this quite interesting and wanted to create something similar. Another reason I chose this project is that I often wake up at night to get water. Turning on a bright light when my eyes have already adjusted to the dark can be uncomfortable, and having to find where my phone is in the first place can be quite the challenge. This made me want to create a night light that turns on automatically and provides a softer light.

I wanted to also make the product more interactive by allowing the user to adjust the brightness, colour and light sensitivity. I added a dashboard to allow the user to control the night light and be able to view the statistics about its usage.

I started by testing the components separately before combining them. Once the Arduino part was working, I started learning how to use Node-RED and how to display the sensor readings on a dashboard.

One of the biggest problems I faced was the slow communication between Arduino and Node-RED. This also affected the accuracy of the statistics. I changed the baud rate from 9600 to 19200 and used Arduino timestamps to make the statistics more accurate.

Another challenge was keeping the joystick and dashboard settings in sync. I solved this by sending the current settings from Arduino back to Node-RED.

I used GitHub throughout the project to keep track of my progress and changes.

Throughout this project, I learned more about Arduino, Node-RED and serial communication. I was also introduced to basic JavaScript, HTML and CSS.

If I were to do this project again, I would start learning Node-RED earlier and manage my time better. I would also try to improve the accuracy of the distance sensor and make the dashboard update more smoothly.



## Sources and AI Tools used
### Sources
- Computer Toolkit course materials
- Arduino documentation
- Node-Red documentation
- [Dachboard background image](https://images.openai.com/static-rsc-4/A_lCUDm6juEGMs123BEaE7vlA-bUASKA0LXUfQkzu5Faanr7TNGclaIc5KLXNE9GSKXYTp5NJg55AMirwQhYxk2mQ67BVBIU5_6j0yFVREmK4F7VNSnG6E3JFacu-r1eCVGXczJydcSuU4_ES6gxLXRpvx_raQBbKfWRNbxkcaD8dWLePrDbwyrtpJVYNidC?purpose=fullsize)
- Tinkercad

### AI Tools Used
I used Chatgpt, Claude and Notebooklm throughout the project to help guide me with:

- Planning and organizing the project
- Used Notebook to take notes from the videos posted on Canvas
- Understanding Arduino and Node-Red
- Writing and understanding parts of the code
- Finding and helping fix errors
- Learning JavaScript, HTML and CSS.
- Improving the dashboard design
- Understanding how to write code commits and improving GitHub commit descriptions.
- Structuring and wording corrections for README
- Preparing for the defense

I used Tinkercad during the early stages of the project while I was understanding the components and testing parts of the circuit. I also tested the code and features on my physical Arduino setup and made changes when something did not work as needed to.

