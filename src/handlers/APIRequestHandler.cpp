#include "APIRequestHandler.hpp"
#include "../utils/XmlToJsonConverter.hpp"
#include "Poco/StreamCopier.h"
#include "Poco/JSON/Object.h"
#include "Poco/Util/Application.h"
#include <sstream>
#include <iostream>

void APIRequestHandler::handleRequest(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response)
{
    if (request.getMethod() == Poco::Net::HTTPServerRequest::HTTP_POST)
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
            std::ostream &ostr = response.send();
            ostr << "{\"error\":\"Invalid XML data format: " << e.what() << "\"}";
        }
    }
    else
    {
        response.setStatus(Poco::Net::HTTPResponse::HTTP_METHOD_NOT_ALLOWED);
        response.setContentType("text/html");
        std::ostream &ostr = response.send();
        ostr << "<html><body><h1>405 - Method Not Allowed</h1><p>This endpoint only accepts POST requests.</p></body></html>";
    }
}