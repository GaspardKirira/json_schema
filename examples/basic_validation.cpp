#include <json_schema/json_schema.hpp>
#include <iostream>

using json = nlohmann::json;

int main()
{
  json schema = {
      {"type", "object"},
      {"required", {"name", "age"}},
      {"properties", {{"name", {{"type", "string"}, {"minLength", 2}}}, {"age", {{"type", "integer"}, {"minimum", 0}}}}}};

  json payload = {
      {"name", "Gaspard"},
      {"age", 25}};

  auto errors = json_schema::validate(schema, payload);

  if (errors.empty())
  {
    std::cout << "Payload valid\n";
  }
  else
  {
    for (const auto &e : errors)
      std::cout << e.path << " -> " << e.message << "\n";
  }
}
