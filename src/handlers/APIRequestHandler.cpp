#include "APIRequestHandler.hpp"
#include "../utils/XmlToJsonConverter.hpp"
#include "../utils/JsonToXmlConverter.hpp"
#include "Poco/StreamCopier.h"
#include "Poco/JSON/Object.h"
#include "Poco/String.h"
#include "Poco/Util/Application.h"
#include <sstream>
#include <iostream>

void APIRequestHandler::handleXmlToJson(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response)
{
    std::stringstream ss;
    Poco::StreamCopier::copyStream(request.stream(), ss);
    std::string xmlBody = ss.str();

    try
    {
        Poco::JSON::Object::Ptr result = XmlToJsonConverter::convert(xmlBody);

        response.setStatus(Poco::Net::HTTPResponse::HTTP_OK);
        response.setContentType("application/json");
        std::ostream &ostr = response.send();
        result->stringify(ostr, 2);
    }
    catch (const std::exception &e)
    {
        Poco::Util::Application::instance().logger().error(std::string("Failed to process XML: ") + e.what());
        response.setStatus(Poco::Net::HTTPResponse::HTTP_BAD_REQUEST);
        response.setContentType("application/json");
        Poco::JSON::Object errorObj;
        errorObj.set("error", "Invalid XML data format: " + std::string(e.what()));
        std::ostream &ostr = response.send();
        errorObj.stringify(ostr);
    }
}

void APIRequestHandler::handleJsonToXml(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response)
{
    std::stringstream ss;
    Poco::StreamCopier::copyStream(request.stream(), ss);
    std::string jsonBody = ss.str();
    Poco::trimInPlace(jsonBody);

    Poco::Util::Application::instance().logger().information("Processing JSON body for /json-to-xml \n");

    try
    {
        std::string result = JsonToXmlConverter::convert(jsonBody);

        response.setStatus(Poco::Net::HTTPResponse::HTTP_OK);
        response.setContentType("application/xml");
        std::ostream &ostr = response.send();
        ostr << result;
    }
    catch (const std::exception &e)
    {
        Poco::Util::Application::instance().logger().error(std::string("Failed to process JSON: ") + e.what());
        response.setStatus(Poco::Net::HTTPResponse::HTTP_BAD_REQUEST);
        response.setContentType("application/json");
        Poco::JSON::Object errorObj;
        errorObj.set("error", "Invalid JSON data format: " + std::string(e.what()));
        std::ostream &ostr = response.send();
        errorObj.stringify(ostr);
    }
}

void APIRequestHandler::handleRequest(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response)
{
    if (request.getMethod() == Poco::Net::HTTPServerRequest::HTTP_POST)
    {
        if (request.getURI() == "/api/convert")
        {
            std::string contentType = request.getContentType();
            if (contentType.find("application/xml") != std::string::npos)
            {
                handleXmlToJson(request, response);
            }
            else if (contentType.find("application/json") != std::string::npos)
            {
                handleJsonToXml(request, response);
            }
            else
            {
                response.setStatus(Poco::Net::HTTPResponse::HTTP_UNSUPPORTED_MEDIA_TYPE);
                response.setContentType("text/html");
                std::ostream &ostr = response.send();
                ostr << "<html><body><h1>415 - Unsupported Media Type</h1><p>Please send 'application/xml' or 'application/json'.</p></body></html>";
            }
        }
        else
        {
            response.setStatus(Poco::Net::HTTPResponse::HTTP_NOT_FOUND);
            response.setContentType("text/html");
            std::ostream &ostr = response.send();
            ostr << "<html><body><h1>404 - Not Found</h1><p>Use POST /api/convert.</p></body></html>";
        }
    }
    else
    {
        response.setStatus(Poco::Net::HTTPResponse::HTTP_METHOD_NOT_ALLOWED);
        response.setContentType("text/html");
        std::ostream &ostr = response.send();
        ostr << "<html><body><h1>405 - Method Not Allowed</h1><p>This server only accepts POST requests.</p></body></html>";
    }
}