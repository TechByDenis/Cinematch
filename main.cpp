#include "ApiClient.h"
#include "Chatbot.h"
#include "Recommender.h"

int main() {
    const std::string apiKey = "API_KEY";

    ApiClient client(apiKey);
    Recommender recommender;
    Chatbot chatbot(client, recommender);
    chatbot.run();
    return 0;
}
