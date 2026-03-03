#include <iostream>
#include <cassert>
#include <string>
#include <RequestBuilder/RequestBuilder.h>

using json = nlohmann::json;

void test_initialize_request_with_null_id() {
    Request request;
    std::string action_name = "TestAction";
    json data = {{"key", "value"}};

    request.InitializeRequest(action_name, data, nullptr);

    json result = json::parse(request.body);
    assert(result["index"] == action_name);
    assert(result["data"] == data);
    assert(result.find("id") == result.end());
    assert(result.contains("transaction_id"));
    std::cout << "test_initialize_request_with_null_id passed" << std::endl;
}

void test_initialize_request_with_valid_id() {
    Request request;
    std::string action_name = "TestAction";
    json data = {{"key", "value"}};
    size_t test_id = 12345;

    request.InitializeRequest(action_name, data, &test_id);

    json result = json::parse(request.body);
    assert(result["index"] == action_name);
    assert(result["data"] == data);
    assert(result["id"] == test_id);
    assert(result.contains("transaction_id"));
    std::cout << "test_initialize_request_with_valid_id passed" << std::endl;
}

int main() {
    test_initialize_request_with_null_id();
    test_initialize_request_with_valid_id();
    return 0;
}
