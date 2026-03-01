#ifndef JSON_SCHEMA_JSON_SCHEMA_HPP
#define JSON_SCHEMA_JSON_SCHEMA_HPP

/**
 * @file json_schema.hpp
 * @brief Minimal JSON Schema subset validator.
 *
 * Supported keywords:
 * - type: object | string | number | integer | boolean
 * - properties
 * - required
 * - minLength / maxLength
 * - minimum / maximum
 *
 * Designed for API payload validation.
 *
 * Requires: nlohmann::json (header-only).
 * C++17+
 */

#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <stdexcept>

namespace json_schema
{
  using json = nlohmann::json;

  struct ValidationError
  {
    std::string path;
    std::string message;
  };

  namespace detail
  {
    inline void add_error(std::vector<ValidationError> &errors,
                          const std::string &path,
                          const std::string &message)
    {
      errors.push_back({path, message});
    }

    inline bool check_type(const json &value,
                           const std::string &type)
    {
      if (type == "object")
        return value.is_object();
      if (type == "string")
        return value.is_string();
      if (type == "number")
        return value.is_number();
      if (type == "integer")
        return value.is_number_integer();
      if (type == "boolean")
        return value.is_boolean();
      return false;
    }

    inline void validate_internal(const json &schema,
                                  const json &data,
                                  std::vector<ValidationError> &errors,
                                  const std::string &path)
    {
      // type
      if (schema.contains("type"))
      {
        std::string type = schema["type"].get<std::string>();
        if (!check_type(data, type))
        {
          add_error(errors, path, "type mismatch: expected " + type);
          return;
        }
      }

      // string constraints
      if (data.is_string())
      {
        const auto &s = data.get_ref<const std::string &>();

        if (schema.contains("minLength"))
        {
          if (s.size() < schema["minLength"].get<std::size_t>())
            add_error(errors, path, "minLength violated");
        }

        if (schema.contains("maxLength"))
        {
          if (s.size() > schema["maxLength"].get<std::size_t>())
            add_error(errors, path, "maxLength violated");
        }
      }

      // numeric constraints
      if (data.is_number())
      {
        double v = data.get<double>();

        if (schema.contains("minimum"))
        {
          if (v < schema["minimum"].get<double>())
            add_error(errors, path, "minimum violated");
        }

        if (schema.contains("maximum"))
        {
          if (v > schema["maximum"].get<double>())
            add_error(errors, path, "maximum violated");
        }
      }

      // object handling
      if (data.is_object())
      {
        // required
        if (schema.contains("required"))
        {
          for (const auto &req : schema["required"])
          {
            std::string key = req.get<std::string>();
            if (!data.contains(key))
            {
              add_error(errors,
                        path + "/" + key,
                        "required property missing");
            }
          }
        }

        // properties
        if (schema.contains("properties"))
        {
          for (auto it = schema["properties"].begin();
               it != schema["properties"].end(); ++it)
          {
            const std::string key = it.key();
            const json &sub_schema = it.value();

            if (data.contains(key))
            {
              validate_internal(
                  sub_schema,
                  data.at(key),
                  errors,
                  path + "/" + key);
            }
          }
        }
      }
    }
  }

  /**
   * @brief Validate JSON data against schema.
   *
   * @param schema JSON schema definition
   * @param data JSON data to validate
   * @return vector of validation errors (empty if valid)
   */
  inline std::vector<ValidationError>
  validate(const json &schema, const json &data)
  {
    std::vector<ValidationError> errors;
    detail::validate_internal(schema, data, errors, "");
    return errors;
  }

  /**
   * @brief Validate and throw if invalid.
   */
  inline void validate_or_throw(const json &schema,
                                const json &data)
  {
    auto errors = validate(schema, data);
    if (!errors.empty())
    {
      throw std::runtime_error(
          "json_schema: validation failed at " +
          errors.front().path + " -> " +
          errors.front().message);
    }
  }

} // namespace json_schema

#endif
