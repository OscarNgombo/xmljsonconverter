#include "JsonToXmlConverter.hpp"
#include "../../lib/pugixml-1.15/src/pugixml.hpp"
#include "Poco/JSON/Parser.h"
#include "Poco/JSON/Query.h"
#include "Poco/JSON/Array.h"
#include "Poco/Dynamic/Var.h"
#include "Poco/Exception.h"
#include "Poco/String.h"
#include "Poco/Util/Application.h"
#include <sstream>
#include <stdexcept>

namespace
{
    void addChild(pugi::xml_node &parent, const char *name, const std::string &value)
    {
        if (!value.empty())
        {
            parent.append_child(name).text().set(value.c_str());
        }
    }

    void convertStudent(const Poco::Dynamic::Var &studentJsonVar, pugi::xml_node &xmlParentNode)
    {
        try
        {
            Poco::JSON::Query query(studentJsonVar);

            pugi::xml_node studentNode = xmlParentNode.append_child("student");

            auto addChildFromPath = [&](pugi::xml_node &parent, const char *xmlName, const std::string &jsonPath)
            {
                try
                {
                    Poco::Dynamic::Var value = query.find(jsonPath);
                    if (!value.isEmpty())
                    {
                        if (value.isBoolean())
                        {
                            addChild(parent, xmlName, value.convert<bool>() ? "true" : "false");
                        }
                        else
                        {
                            addChild(parent, xmlName, value.toString());
                        }
                    }
                }
                catch (const Poco::NotFoundException &)
                {
                    Poco::Util::Application::instance().logger().debug("Optional JSON path not found: " + jsonPath);
                }
            };

            // Identity
            addChildFromPath(studentNode, "id", "identity.id");
            addChildFromPath(studentNode, "firstName", "identity.studentName.firstName");
            addChildFromPath(studentNode, "middleName", "identity.studentName.middleName");
            addChildFromPath(studentNode, "lastName", "identity.studentName.lastName");
            addChildFromPath(studentNode, "email", "identity.email");
            addChildFromPath(studentNode, "age", "identity.age");
            addChildFromPath(studentNode, "birthDate", "identity.birthDate");

            // Address
            try
            {
                if (!query.find("address").isEmpty())
                {
                    pugi::xml_node addressNode = studentNode.append_child("address");
                    addChildFromPath(addressNode, "street", "address.street");
                    addChildFromPath(addressNode, "city", "address.city");
                    addChildFromPath(addressNode, "state", "address.state");
                    addChildFromPath(addressNode, "zipCode", "address.zipCode");
                }
            }
            catch (const Poco::NotFoundException &) {}

            // Academics
            addChildFromPath(studentNode, "major", "academics.major");
            addChildFromPath(studentNode, "gpa", "academics.gpa");
            addChildFromPath(studentNode, "enrollmentDate", "academics.enrollmentDate");
            addChildFromPath(studentNode, "isActive", "academics.isActive");

            // Courses
            try
            {
                Poco::Dynamic::Var coursesVar = query.find("courses");
                if (!coursesVar.isEmpty() && coursesVar.isVector())
                {
                    Poco::JSON::Array::Ptr coursesArray = coursesVar.extract<Poco::JSON::Array::Ptr>();
                    if (coursesArray->size() > 0)
                    {
                        pugi::xml_node coursesNode = studentNode.append_child("courses");
                        for (size_t i = 0; i < coursesArray->size(); ++i)
                        {
                            pugi::xml_node courseNode = coursesNode.append_child("course");
                            std::string basePath = "courses[" + std::to_string(i) + "]";
                            addChildFromPath(courseNode, "code", basePath + ".code");
                            addChildFromPath(courseNode, "name", basePath + ".name");
                            addChildFromPath(courseNode, "credits", basePath + ".credits");
                            addChildFromPath(courseNode, "grade", basePath + ".grade");
                        }
                    }
                }
            }
            catch (const Poco::NotFoundException &) {}
        }
        catch (const Poco::BadCastException &)
        {
            Poco::Util::Application::instance().logger().error("Data passed to convertStudent was not a valid JSON object: ");
            throw std::runtime_error("Invalid student data format: expected a student object.");
        }
    }
}

std::string JsonToXmlConverter::convert(const std::string &jsonBody)
{
    Poco::JSON::Parser parser;
    Poco::Dynamic::Var result;

    try
    {
        result = parser.parse(jsonBody);
    }
    catch (const Poco::Exception &e)
    {
        throw std::runtime_error("Failed to parse JSON: " + e.displayText());
    }

    if (result.isString())
    {
        Poco::Util::Application::instance().logger().warning("JSON root was a string; attempting to re-parse its content.");
        std::string innerJson = result.convert<std::string>();
        Poco::trimInPlace(innerJson);
        result = parser.parse(innerJson);
    }

    Poco::JSON::Object::Ptr rootObject;
    try
    {
        rootObject = result.extract<Poco::JSON::Object::Ptr>();
    }
    catch (const Poco::BadCastException& e)
    {
        std::string typeName = result.type().name();
        Poco::Util::Application::instance().logger().error("JSON parser returned unexpected type '" + typeName + "'.");
        throw std::runtime_error("JSON root is not a valid object. The parser interpreted it as type: " + typeName);
    }

    pugi::xml_document doc;

    if (rootObject->isArray("students")) {
        Poco::JSON::Array::Ptr studentArray = rootObject->getArray("students");
        if (studentArray->empty()) {
            throw std::runtime_error("The 'students' array is empty.");
        }
        pugi::xml_node studentsNode = doc.append_child("students");
        for(size_t i = 0; i < studentArray->size(); ++i){
            convertStudent(studentArray->get(i), studentsNode);
        }
    } else if (rootObject->isArray("student")) {
        Poco::JSON::Array::Ptr studentArray = rootObject->getArray("student");
        if (studentArray->empty()) {
            throw std::runtime_error("The 'student' array is empty.");
        }
        pugi::xml_node studentsNode = doc.append_child("students");
        for(size_t i = 0; i < studentArray->size(); ++i){
            convertStudent(studentArray->get(i), studentsNode);
        }
    } else {
        convertStudent(rootObject, doc);
    }

    std::stringstream ss;
    doc.save(ss, "  ", pugi::format_default, pugi::encoding_utf8);
    return ss.str();
}