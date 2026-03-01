#include <json_schema/json_schema.hpp>
#include <iostream>

using json = nlohmann::json;

int main()
{
  json schema = {
      {"type", "object"},
      {"required", {"email"}},
      {"properties", {{"email", {{"type", "string"}, {"minLength", 5}}}}}};

  json payload = {
      {"email", "a@b"}};

  try
  {
    json_schema::validate_or_throw(schema, payload);
    std::cout << "Valid payload\n";
  }
  catch (const std::exception &e)
  {
    std::cout << "Validation failed: "
              << e.what() << "\n";
  }
}
