
#include <iostream>
#include <vector>
#include <cmath>
#include "httplib.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void merge(std::vector<double>& arr, int left, int mid, int right) {
    std::vector<double> temp;
    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp.push_back(arr[i++]);
        else
            temp.push_back(arr[j++]);
    }

    while (i <= mid)
        temp.push_back(arr[i++]);

    while (j <= right)
        temp.push_back(arr[j++]);

    for (int k = 0; k < temp.size(); k++)
        arr[left + k] = temp[k];
}

void mergeSort(std::vector<double>& arr, int left, int right) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

int main() {
    httplib::Server server;

    server.Post("/sort", [](const httplib::Request& req, httplib::Response& res) {
        json data = json::parse(req.body, nullptr, false);

        if (data.is_discarded() || !data.is_object() ||
            !data.contains("numbers") || !data["numbers"].is_array()) {
            res.status = 400;
            res.set_content(R"({"error":"Expected an array of numbers"})", "application/json");
            return;
        }

        std::vector<double> numbers;

        for (const auto& value : data["numbers"]) {
            if (!value.is_number() || !std::isfinite(value.get<double>())) {
                res.status = 400;
                res.set_content(R"({"error":"All elements must be finite numbers"})", "application/json");
                return;
            }

            numbers.push_back(value.get<double>());
        }

        if (!numbers.empty())
            mergeSort(numbers, 0, static_cast<int>(numbers.size()) - 1);

        res.set_content(json{{"sorted", numbers}}.dump(), "application/json");
    });


server.Get("/openapi.json", [](const httplib::Request&, httplib::Response& res) {
    const std::string spec = R"JSON(
{
  "openapi": "3.0.0",
  "info": {
    "title": "Vector Sorting API",
    "version": "1.0.0",
    "description": "API для сортировки массива вещественных чисел по возрастанию"
  },
  "servers": [
    {
      "url": "http://localhost:8080"
    }
  ],
  "paths": {
    "/sort": {
      "post": {
        "summary": "Сортировка массива чисел",
        "requestBody": {
          "required": true,
          "content": {
            "application/json": {
              "schema": {
                "type": "object",
                "required": ["numbers"],
                "properties": {
                  "numbers": {
                    "type": "array",
                    "items": {
                      "type": "number",
                      "format": "double"
                    },
                    "example": [5.2, 1.4, 8.7, 3.1]
                  }
                }
              }
            }
          }
        },
        "responses": {
          "200": {
            "description": "Отсортированный массив",
            "content": {
              "application/json": {
                "schema": {
                  "type": "object",
                  "properties": {
                    "sorted": {
                      "type": "array",
                      "items": {
                        "type": "number"
                      }
                    }
                  }
                },
                "example": {
                  "sorted": [1.4, 3.1, 5.2, 8.7]
                }
              }
            }
          },
          "400": {
            "description": "Некорректные входные данные"
          }
        }
      }
    }
  }
}
)JSON";

    res.set_content(spec, "application/json");
});

server.Get("/swagger", [](const httplib::Request&, httplib::Response& res) {
    const std::string html = R"HTML(
<!DOCTYPE html>
<html>
<head>
    <title>Swagger UI - Vector Sorting API</title>
    <link rel="stylesheet"
          href="https://unpkg.com/swagger-ui-dist@5/swagger-ui.css">
</head>
<body>
    <div id="swagger-ui"></div>
    <script src="https://unpkg.com/swagger-ui-dist@5/swagger-ui-bundle.js"></script>
    <script>
        SwaggerUIBundle({
            url: "/openapi.json",
            dom_id: "#swagger-ui"
        });
    </script>
</body>
</html>
)HTML";

    res.set_content(html, "text/html; charset=utf-8");
});


    std::cout << "Server is running at http://localhost:8080" << std::endl;
    server.listen("localhost", 8080);

    return 0;
}
