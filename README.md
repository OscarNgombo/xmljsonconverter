# XML-JSON Converter

This project is a C++ application that provides a web server for converting data between XML and JSON formats.

## Features

- Converts XML to JSON.
- Converts JSON to XML.
- Exposes a simple HTTP API for conversions.

## Dependencies

- [Poco](https://pocoproject.org/) (Net, Util, JSON)
- [pugixml](https://pugixml.org/)

## Build

1. **Clone the repository:**
   ```bash
   git clone <repository-url>
   cd xmljsonconverter
   ```

2. **Create a build directory:**
   ```bash
   mkdir build
   cd build
   ```

3. **Run CMake and build the project:**
   ```bash
   cmake ..
   make
   ```

## Usage

1. **Run the server:**
   ```bash
   ./xmljsonconverter
   ```
   The server will start on port 8080.

2. **Use the API endpoints:**

   - **XML to JSON:**
     - **Endpoint:** `/api/convert`
     - **Method:** `POST`
     - **Body:** Raw XML data.
     - **Example:**
       ```bash
       curl -X POST -H "Content-Type: application/xml" --data "<root><key>value</key></root>" http://localhost:8080/api/convert
       ```

   - **JSON to XML:**
     - **Endpoint:** `/api/convert`
     - **Method:** `POST`
     - **Body:** JSON data.
     - **Example:**
       ```bash
       curl -X POST -H "Content-Type: application/json" --data '{"root":{"key":"value"}}' http://localhost:8080/api/convert
       ```
## Comments From me
   - Enjoy your coding if you need any assistance or want to contribute don't hesitate to reachout or creating a Fork! Happy coding! 😊