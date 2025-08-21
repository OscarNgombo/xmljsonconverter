#ifndef XMLTOCONVERTER_HPP
#define XMLTOCONVERTER_HPP

#include "Poco/JSON/Object.h"
#include <string>

class XmlToJsonConverter
{
public:
    static Poco::JSON::Object::Ptr convert(const std::string &xmlBody);

private:
    static std::string normalizeAndFormatDate(const std::string &dateStr, const std::string &outputFormat);
};

#endif // XMLTOCONVERTER_HPP