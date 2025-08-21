#include "Poco/Net/HTTPServer.h"
#include "Poco/Net/HTTPRequestHandlerFactory.h"
#include "Poco/Net/ServerSocket.h"
#include "Poco/Util/ServerApplication.h"
#include "src/handlers/APIRequestHandler.hpp"
#include <vector>

class APIRequestHandlerFactory : public Poco::Net::HTTPRequestHandlerFactory
{
public:
    Poco::Net::HTTPRequestHandler *createRequestHandler(const Poco::Net::HTTPServerRequest &request) override
    {
        return new APIRequestHandler;
    }
};

class WebServerApp : public Poco::Util::ServerApplication
{
protected:
    int main(const std::vector<std::string> &args) override
    {
        unsigned short port = 8080;
        Poco::Net::ServerSocket svs(port);
        Poco::Net::HTTPServer srv(new APIRequestHandlerFactory, svs, new Poco::Net::HTTPServerParams);

        srv.start();
        logger().information("Server started on port %hu.", port);

        waitForTerminationRequest();

        logger().information("Stopping server...");
        srv.stop();

        return Application::EXIT_OK;
    }
};

int main(int argc, char **argv)
{
    WebServerApp app;
    return app.run(argc, argv);
}
