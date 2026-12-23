## Title of the Project

# Real-Time SOS-Based Emergency Patient Transport and Hospital Coordination System

ResQRoute is a real-time SOS-based emergency patient transport system designed to connect ambulances with suitable hospitals based on patient medical conditions, specialist availability, ICU facilities, and hospital resources. The system helps ambulance personnel identify and coordinate with the most appropriate hospital during medical emergencies, reducing delays in emergency patient transportation and improving access to timely medical care.
About

## About

ResQRoute SOS is a software-based emergency healthcare coordination platform developed to improve the hospital selection process during ambulance emergencies. In traditional emergency situations, ambulance personnel often face difficulties identifying nearby hospitals with the required specialists, ICU facilities, and medical resources. This can lead to delays in patient admission and treatment.

This project aims to overcome these challenges through a real-time SOS-based hospital coordination system. The ambulance dashboard allows ambulance personnel to record the patient's medical condition through voice input. The recorded voice is converted into text, translated when necessary, and processed to extract important patient details.

Based on the patient's condition, the system evaluates available hospitals using factors such as specialist availability, ICU facilities, bed availability, medical resources, and geographical distance. The most suitable hospitals receive SOS requests through their hospital dashboards. Once a hospital accepts the request, its details and location are shared with the ambulance personnel along with navigation support.

ResQRoute aims to reduce emergency response delays, improve hospital coordination, and support faster decision-making during critical medical situations.

## Features

- Real-Time SOS Request: Enables ambulance personnel to send emergency requests to suitable hospitals.
- Voice-Based Patient Information: Allows ambulance personnel to record patient conditions using voice input.
- Speech-to-Text Conversion: Converts recorded voice messages into readable text.
- Language Translation: Supports processing patient information provided in different languages.
- Intelligent Hospital Matching: Identifies suitable hospitals based on patient requirements and available resources.
- Resource-Based Hospital Selection: Considers bed availability, ICU facilities, specialist availability, and medical resources.
- Distance-Based Prioritization: Considers geographical distance while selecting suitable hospitals.
- Hospital Acceptance System: Allows hospitals to accept incoming emergency requests.
- Navigation Support: Provides the accepted hospital's location and navigation assistance.
- Centralized Dashboard: Provides separate dashboards for ambulance personnel and hospitals.
- Reduced Response Time: Minimizes manual communication and delays in hospital selection.

## Requirements

Operating System:

- Windows 10/11 (64-bit) or Ubuntu Linux.

Development Environment:

- Visual Studio Code (VS Code) for coding, debugging, and project development.
- Node.js for server-side development.
- 
Frontend Technologies:

- HTML5 for webpage structure.
- CSS3 for styling and responsive user interfaces.
- JavaScript for interactive functionalities and client-side operations.
- 
Backend Technologies:

- Node.js for server-side execution.
- Express.js for developing REST APIs.
- CORS for handling cross-origin requests.
- Multer for handling voice recording uploads.
  
Voice Processing:

- Speech-to-Text technology for converting voice recordings into text.
- Language translation support for processing multilingual patient information.
  
Data Management:

- JSON-based storage for maintaining hospital details, emergency requests, and resource availability.

Location and Navigation:

- GPS coordinates for identifying hospital locations.
- Map and navigation integration for assisting ambulance personnel in reaching the accepted hospital.
- 
Version Control:

- Git and GitHub for source code management and collaborative development.
  

## System Architecture

System Workflow:

1. Ambulance personnel enter patient details through voice recording.
2. The recorded voice is converted into text and translated if required.
3. The system extracts relevant patient condition details.
4. An SOS request is generated and sent to the hospital-matching module.
5. The system evaluates hospitals based on specialist availability, ICU facilities, bed availability, medical resources, and distance.
6. Suitable hospitals receive the emergency request.
7. A hospital reviews and accepts the request.
8. The accepted hospital details and location are displayed on the ambulance dashboard.
9. Navigation assistance is provided to reach the selected hospital.

<img width="350" height="247" alt="image" src="https://github.com/user-attachments/assets/a42488c7-e0f5-4163-95a5-e02ff6811b6b" />



## Output

# Output 1 – Ambulance Dashboard

Displays the ambulance dashboard, allowing ambulance personnel to record patient conditions, generate SOS requests, and view emergency request status.

<img width="1917" height="1031" alt="Screenshot 2026-10-26 131412" src="https://github.com/user-attachments/assets/b5db2ff2-a986-45ee-b866-f2733e61a0aa" />


# Output 2 – Hospital Dashboard

Displays the hospital dashboard, allowing hospital personnel to accept or decline the request based on the availability.

<img width="1900" height="1082" alt="Screenshot 2026-10-26 131444" src="https://github.com/user-attachments/assets/6058b9e5-1eff-46cf-a345-3b2cfa3f4679" />

# Output 3 – Hospital Matching Dashboard

Displays the list of suitable hospitals based on patient requirements, available resources, and geographical distance.

<img width="1901" height="1032" alt="Screenshot 2026-10-26 131524" src="https://github.com/user-attachments/assets/72edaf1a-8a2d-4d20-8f5d-facd0f34dedf" />

# Output 4 – Hospital Acceptance and Navigation

Displays the hospital acceptance confirmation along with hospital details and location for navigation.

<img width="1902" height="1032" alt="Screenshot 2026-10-26 131925" src="https://github.com/user-attachments/assets/b501c25e-eb5d-4302-a804-70cfabf8ef9d" />

<img width="1913" height="1036" alt="Screenshot 2026-10-26 131456" src="https://github.com/user-attachments/assets/76a6b437-3ece-43df-a29a-67966f1f5553" />

# Performance Evaluation:

The system evaluates hospital suitability using a weighted scoring mechanism based on:
- Specialist availability.
- ICU availability.
- Bed availability.
- Required medical equipment and facilities.
- Geographical distance.
Note: Actual performance metrics such as matching accuracy and response time should be added after testing the implemented system. Do not use assumed accuracy percentages.

## Results and Impact

The ResQRoute SOS system provides an efficient approach to emergency patient transport and hospital coordination. By integrating voice-based patient information collection, speech-to-text conversion, language translation, and intelligent hospital matching, the system helps ambulance personnel identify suitable hospitals based on the patient's medical requirements.

The platform reduces the need for repeated manual communication between ambulance personnel and hospitals. Its resource-based hospital selection mechanism helps ensure that patients are directed towards hospitals with appropriate medical facilities and specialist availability.

The project has the potential to improve emergency coordination, reduce delays in hospital selection, and support faster decision-making during critical medical situations.

ResQRoute serves as a foundation for future developments in smart healthcare systems, emergency response management, and technology-driven patient transportation.

## Articles published / References

[1]A. J. Caicedo Rolón, and L. Rivera Cadavid, “Hospital selection in emergency medical service systems: A literature review”, Revista Gerencia y Políticas de Salud, 2021. doi: 10.11144/Javeriana.rgps20.hsem.
[2] ABC transporter is developed to transport a patient requiring medical attention to a hospital in a timely fashion without causing delay in treatment.Patients needing medical care are taken by an ABC transporter to the hospital to be cared for within the shortest time.
[3] S.-N. Shetab-Boushehri, P. Rajabi and R. Mahmoudi, “Using recurrent traffic congestion and event variability for modelling location–allocation of the emergency medical service stations and routing the ambulances: A real case study,” vol. 2 of Healthcare Analytics, Art. no. 100048, Nov. 2022, doi: 10.1016/j.health.2022.100048.
[4] 515-526, G. Allon, S. Deo, and W. Lin, “The impact of size and occupancy of hospital on the extent of ambulance diversion: Theory and evidence,” Operations Research, vol. 61, no. 3, pp. 515-526. 544–562, 2013, doi: 10.1287/opre.2013.1176.




