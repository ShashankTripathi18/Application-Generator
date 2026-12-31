# Application Generator (C Project)

A simple, menu-driven C program that automatically generates formatted applications (such as casual leave applications) directly in the terminal based on user input.

## Features
- **Automated Formatting:** Quickly generates structured applications without manual typing.
- **User Input Handling:** Captures details like Name, Section, Enrollment Number, Date Range (From/To), and Reason.
- **Input Buffer Management:** Uses a custom `clearBuffer()` helper function to safely flush leftover newlines and handle multi-word inputs cleanly.

## Tech Stack
- **Language:** C
- **Compiler:** GCC (MinGW on Windows / GCC on Linux)

## How to Run Locally

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/ShashankTripathi18/application-generator.git](https://github.com/ShashankTripathi18/application-generator.git)
   cd application-generator
