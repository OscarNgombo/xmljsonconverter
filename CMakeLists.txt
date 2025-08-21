cmake_minimum_required(VERSION 3.10)
project(xmljsonconverter)

set(CMAKE_CXX_STANDARD 20)

include_directories(lib/pugixml-1.15/src)

find_package(Poco REQUIRED Net Util JSON)

add_executable(xmljsonconverter
    main.cpp
    src/handlers/APIRequestHandler.cpp
    src/utils/XmlToJsonConverter.cpp
    lib/pugixml-1.15/src/pugixml.cpp)

target_link_libraries(xmljsonconverter PRIVATE Poco::Net Poco::Util Poco::JSON)
