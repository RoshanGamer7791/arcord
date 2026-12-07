//
// Created by Roshan on 07/12/2026.
//

#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <array>
#include <vector>
#include <iostream>

using boost::asio::ip::udp;
using json = nlohmann::json;

int main(int argc, char* argv[]) {
    boost::asio::io_context io;
    udp::socket sock(io, udp::endpoint(udp::v4(), 8080));

    std::array<char, 4096> buf;
    udp::endpoint addr;

    std::vector<std::string> connected_users;

    json messages = json::array();

    while (true) {
        size_t len = sock.receive_from(boost::asio::buffer(buf), addr);
        json data = json::parse(buf.begin(), buf.begin() + len, nullptr, false);

        if (data.is_discarded()) {
            std::cerr << "Invalid JSON from " << addr << '\n';
            continue;
        }

        std::string type = data.value("type", "");
        if (type == "conn") {
            connected_users.push_back(data.value("username", ""));
            messages.push_back(std::format("{} has came online", data["username"].get<std::string>()));
        }
        if (type == "dis") {
            std::erase(connected_users, data.value("username", ""));
            messages.push_back(std::format("{} has came offline", data["username"].get<std::string>()));
        }

        if (type == "message") {
            messages.push_back(std::format("{}: {}", data["username"].get<std::string>(), data["message"].get<std::string>()));
        }

        if (type == "GET") {
            std::string request = data["request"].get<std::string>();
            if (request == "messages") {
                std::string raw = messages.dump();
                sock.send_to(boost::asio::buffer(raw), addr);
            }
            if (request == "users_online") {
                std::string raw = messages.dump();
                sock.send_to(boost::asio::buffer(raw), addr);
            }
        }
    }
}
