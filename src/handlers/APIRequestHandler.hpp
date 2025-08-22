#ifndef APIREQUESTHANDLER_HPP
#define APIREQUESTHANDLER_HPP

#include "Poco/Net/HTTPRequestHandler.h"
#include "Poco/Net/HTTPServerRequest.h"
#include "Poco/Net/HTTPServerResponse.h"

class APIRequestHandler : public Poco::Net::HTTPRequestHandler
{
public:
    void handleRequest(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response) override;

private:
    void handleXmlToJson(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response);
    void handleJsonToXml(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response);
};

#endif // APIREQUESTHANDLER_HPP