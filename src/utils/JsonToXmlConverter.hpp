#ifndef JSONTOXMLCONVERTER_HPP
#define JSONTOXMLCONVERTER_HPP

#include <string>

class JsonToXmlConverter
{
public:
    static std::string convert(const std::string &jsonBody);
};

#endif // JSONTOXMLCONVERTER_HPP