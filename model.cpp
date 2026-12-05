#include <httplib.h>
#include <nlohmann/json.hpp>
#include "model.h"
#include <string>

std::string askModel(const std::string& question) {
    httplib::Client client("http://localhost:11434");
    client.set_read_timeout(120);

    nlohmann::json body;
    body["model"] = "llama3.2:1b";
    body["prompt"] = question;
    body["stream"] = false;
    body["system"] = "Answer in one or two short sentences.";

    auto res = client.Post("/api/generate", body.dump(), "application/json");
    
    if (!res) {
        return "Ollama doesnt answer";
    }
    if (res->status != 200) {
        return "Model doesnt work";
    }

    auto data = nlohmann::json::parse(res->body);
    return data["response"].get<std::string>();
}