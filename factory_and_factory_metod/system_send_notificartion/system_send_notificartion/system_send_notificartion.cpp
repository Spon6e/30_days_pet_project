#include <vector>
#include <iostream>
#include <memory>

class Message {
public:
    virtual ~Message() {};
    virtual void send(const std::string& msg) = 0;
    virtual void connect() = 0;
    virtual void disconnect() = 0;
};

class emailMessage : public Message {
public:
    void send(const std::string& msg) override {
        std::cout << "[Email] " << msg << "\n";
    }
    void connect() override {
        std::cout << "[Email] Подключение к SMTP-серверу...\n";
    }
    void disconnect() override {
        std::cout << "[Email] Отключение от SMTP-сервера...\n";
    }
};

class smsMessage : public Message {
public:
    void send(const std::string& msg) override {
        std::cout << "[SMS] " << msg << "\n";
    }
    void connect() override {
        std::cout << "[SMS] Подключение к SMS-шлюзу...\n";
    }
    void disconnect() override {
        std::cout << "[SMS] Отключение от SMS-шлюза...\n";
    }
};

class telegramMessage : public Message {
public:
    void send(const std::string& msg) override {
        std::cout << "[Telegram] " << msg << "\n";
    }
    void connect() override {
        std::cout << "[Telegram] Подключение к Telegram API...\n";
    }
    void disconnect() override {
        std::cout << "[Telegram] Отключение от Telegram API...\n";
    }
};

class MessageSendler {

    virtual std::unique_ptr<Message> create() = 0;
    virtual int counter() = 0;
    virtual void addCount() = 0;
public:
    virtual ~MessageSendler() = default;
    int getSentCount() {
        return counter();
    }
    void sendMess(const std::string& mes) {
        if (mes.empty())
            throw std::runtime_error("Сообщение пустое!");
        std::unique_ptr<Message> msg = create();
        msg->connect();
        msg->send(mes);
        msg->disconnect();
        addCount();
        std::cout << "Сообщение успешно отправлено!\n";
    }
};

class telegramSendler : public MessageSendler{
    static inline int count = 0;
    std::unique_ptr<Message> create() override {
        return std::make_unique<telegramMessage>();
    }
    int counter() override {
        return count;
    }
    void addCount() override {
        ++count;
    }
};

class smsSendler : public MessageSendler {
    static inline int count = 0;
    std::unique_ptr<Message> create() override {
        return std::make_unique<smsMessage>();
    }
    int counter() override {
        return count;
    }
    void addCount() override {
        ++count;
    }
};


class EmailSendler : public MessageSendler {
    static inline int count = 0;
    std::unique_ptr<Message> create() override {
        return std::make_unique<emailMessage>();
    }
    int counter() override {
        return count;
    }
    void addCount() override {
        ++count;
    }
};

int main()
{
    setlocale(LC_ALL, "Russian");
    EmailSendler email;
    smsSendler sms;
    telegramSendler telegram;

    email.sendMess("Ваш заказ оформлен!");
    sms.sendMess("Ваш заказ передан курьеру!");
    telegram.sendMess("Ваш заказ доставлен!");

    email.sendMess("Спасибо за покупку!");

    std::cout << email.getSentCount() << "\n"; // 2
    std::cout << sms.getSentCount()<< "\n";   // 1
}