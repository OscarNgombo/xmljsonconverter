#include "XmlToJsonConverter.hpp"
#include "../../lib/pugixml-1.15/src/pugixml.hpp"
#include "Poco/JSON/Array.h"
#include "Poco/DateTime.h"
#include "Poco/DateTimeParser.h"
#include "Poco/DateTimeFormatter.h"
#include "Poco/Util/Application.h"
#include <stdexcept>
#include <vector>

std::string XmlToJsonConverter::normalizeAndFormatDate(const std::string &dateStr, const std::string &outputFormat)
{
    if (dateStr.empty())
    {
        return "";
    }

    Poco::DateTime dt;
    int timeZoneDifferential;

    const std::vector<std::string> inputFormats = {
        "%d-%m-%Y",
        "%Y-%m-%d"};

    for (const auto &format : inputFormats)
    {
        if (Poco::DateTimeParser::tryParse(format, dateStr, dt, timeZoneDifferential))
        {
            return Poco::DateTimeFormatter::format(dt, outputFormat);
        }
    }

    Poco::Util::Application::instance().logger().warning("Could not parse date '" + dateStr + "' with any known format.");
    return "";
}

Poco::JSON::Object::Ptr XmlToJsonConverter::convert(const std::string &xmlBody)
{
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_string(xmlBody.c_str());

    if (!result)
    {
        throw std::runtime_error("Failed to parse XML: " + std::string(result.description()));
    }

    if (!doc.select_node("/student"))
    {
        throw std::runtime_error("Missing root <student> element in XML.");
    }

    Poco::JSON::Object::Ptr studentObj = new Poco::JSON::Object;

    auto getXPathValue = [&](const char *xpath) -> std::string
    {
        pugi::xpath_node node = doc.select_node(xpath);
        return node ? node.node().child_value() : "";
    };

    Poco::JSON::Object::Ptr nameObj = new Poco::JSON::Object;
    nameObj->set("firstName", getXPathValue("/student/firstName"));
    nameObj->set("middleName", getXPathValue("/student/middleName"));
    nameObj->set("lastName", getXPathValue("/student/lastName"));

    Poco::JSON::Object::Ptr identityObj = new Poco::JSON::Object;
    identityObj->set("id", getXPathValue("/student/id"));
    identityObj->set("studentName", nameObj);
    identityObj->set("email", getXPathValue("/student/email"));

    std::string ageStr = getXPathValue("/student/age");
    if (!ageStr.empty())
    {
        identityObj->set("age", std::stoi(ageStr));
    }
    std::string birthDateStr = getXPathValue("/student/birthDate");
    std::string formattedBirthDate = normalizeAndFormatDate(birthDateStr, "%Y-%m-%d");
    if (!formattedBirthDate.empty())
    {
        identityObj->set("birthDate", formattedBirthDate);
    }

    Poco::JSON::Object::Ptr addressObj = new Poco::JSON::Object;
    addressObj->set("street", getXPathValue("/student/address/street"));
    addressObj->set("city", getXPathValue("/student/address/city"));
    addressObj->set("state", getXPathValue("/student/address/state"));
    addressObj->set("zipCode", getXPathValue("/student/address/zipCode"));

    Poco::JSON::Object::Ptr academicsObj = new Poco::JSON::Object;
    academicsObj->set("major", getXPathValue("/student/major"));
    std::string gpaStr = getXPathValue("/student/gpa");
    if (!gpaStr.empty())
    {
        academicsObj->set("gpa", std::stod(gpaStr));
    }
    std::string enrollmentDateStr = getXPathValue("/student/enrollmentDate");
    std::string formattedEnrollmentDate = normalizeAndFormatDate(enrollmentDateStr, "%Y-%m-%d");
    if (!formattedEnrollmentDate.empty())
    {
        academicsObj->set("enrollmentDate", formattedEnrollmentDate);
    }
    academicsObj->set("isActive", getXPathValue("/student/isActive") == "true");

    Poco::JSON::Array::Ptr coursesArr = new Poco::JSON::Array;
    for (const auto &course_xpath_node : doc.select_nodes("/student/courses/course"))
    {
        pugi::xml_node course_node = course_xpath_node.node();
        Poco::JSON::Object::Ptr courseObj = new Poco::JSON::Object;
        courseObj->set("code", course_node.child_value("code"));
        courseObj->set("name", course_node.child_value("name"));

        std::string creditsStr = course_node.child_value("credits");
        if (!creditsStr.empty())
            courseObj->set("credits", std::stoi(creditsStr));

        courseObj->set("grade", course_node.child_value("grade"));
        coursesArr->add(courseObj);
    }

    studentObj->set("address", addressObj);
    studentObj->set("identity", identityObj);
    studentObj->set("academics", academicsObj);
    studentObj->set("courses", coursesArr);

    Poco::JSON::Array::Ptr studentsArr = new Poco::JSON::Array;
    studentsArr->add(studentObj);

    Poco::JSON::Object::Ptr root = new Poco::JSON::Object;
    root->set("students", studentsArr);

    return root;
}