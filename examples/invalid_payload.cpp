#include <json_schema/json_schema.hpp>
#include <iostream>

using json = nlohmann::json;

int main()
{
  json schema = {
      {"type", "object"},
      {"required", {"username", "score"}},
      {"properties", {{"username", {{"type", "string"}, {"minLength", 3}}}, {"score", {{"type", "number"}, {"minimum", 0}, {"maximum", 100}}}}}};

  json payload = {
      {"username", "ab"},
      {"score", 150}};

  auto errors = json_schema::validate(schema, payload);

  for (const auto &e : errors)
  {
    std::cout << "Error at " << e.path
              << " : " << e.message << "\n";
  }
}
