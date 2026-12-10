//
// Created by Roshan on 10/12/2026.
//

#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <string>
#include <array>
#include <iostream>
#include <QPushButton>
#include <QLineEdit>
#include <QScrollArea>
#include <QWidget>
#include <QVBoxLayout>
#include <QApplication>
#include <QLabel>
#include <QTimer>
#include <QCloseEvent>

using boost::asio::ip::udp;
using json = nlohmann::json;

void send_packet(udp::socket& sock, udp::endpoint& addr, const json& data) {
    std::string raw = data.dump();
    sock.send_to(boost::asio::buffer(raw), addr);
}

json recieve_packet(udp::socket& sock, udp::endpoint& addr) {
    std::array<char, 4096> buf;
    size_t len = sock.receive_from(boost::asio::buffer(buf), addr);
    json data = json::parse(buf.begin(), buf.begin() + len, nullptr, false);
    if (data.is_discarded()) {
        std::cerr << "Invalid JSON from " << addr << '\n';
    }
    return data;
}

class App: public QWidget {
private:
    boost::asio::io_context io;
    udp::endpoint addr{
        boost::asio::ip::make_address_v4("127.0.0.1"),
            8080
    };
    udp::socket sock{io, udp::v4()};
    json old_messages;
    QScrollArea* messages;
    QWidget* messages_w;
    QVBoxLayout* messages_l;
protected:
    void closeEvent(QCloseEvent* event) override {
        send_packet(this->sock, this->addr, {
            {"type", "dis"},
            {"username", "Test"}
        });
        event->accept();
    }
public:
    App() {
        send_packet(this->sock, this->addr, {
            {"type", "conn"},
            {"username", "Test"}
        });
        this->messages = new QScrollArea(this);
        this->messages->setGeometry(0, 0, this->width() - 100, this->height() - 100);
        this->messages->setWidgetResizable(true);
        this->messages_w = new QWidget();
        this->messages->setWidget(this->messages_w);
        this->messages_l = new QVBoxLayout(this->messages_w);

        QTimer* messagesLoop = new QTimer(this);
        this->connect(messagesLoop, &QTimer::timeout, this, &App::getMessages);
        messagesLoop->start(100);
    }

    void getMessages() {
        send_packet(this->sock, this->addr, {
            {"type", "GET"},
            {"request", "messages"}
        });
        json new_messages = recieve_packet(this->sock, this->addr);

        if (new_messages == old_messages || new_messages.is_discarded()) return;
        this->old_messages = new_messages;

        for (QLabel* label: this->messages_w->findChildren<QLabel*>()) label->deleteLater();
        for (const auto& val: new_messages.items()) {
            if (!val.value().is_string()) continue;
            QLabel* msgLabel = new QLabel(
                QString::fromStdString(val.value().get<std::string>()),
                this->messages_w
            );
            this->messages_l->addWidget(msgLabel);
        }
    }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    App win;
    win.show();
    return QCoreApplication::exec();
}
