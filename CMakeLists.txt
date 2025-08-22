cmake_minimum_required(VERSION 3.10)
project(xmljsonconverter)

set(CMAKE_CXX_STANDARD 20)

set(Poco_STATIC ON)
find_package(Poco REQUIRED Net Util JSON)

# Add these lines for static linking
find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)

# Link against the additional libraries for static linking
link_libraries(Poco::Net Poco::Util Poco::JSON OpenSSL::SSL OpenSSL::Crypto Threads::Threads)


add_executable(xmljsonconverter
    main.cpp
    src/handlers/APIRequestHandler.cpp
    src/utils/XmlToJsonConverter.cpp
    src/utils/JsonToXmlConverter.cpp
    lib/pugixml-1.15/src/pugixml.cpp)

target_include_directories(xmljsonconverter PRIVATE lib/pugixml-1.15/src)
target_link_libraries(xmljsonconverter PRIVATE Poco::Net Poco::Util Poco::JSON)
