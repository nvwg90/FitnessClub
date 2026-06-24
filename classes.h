#ifndef CLASSES_H
#define CLASSES_H

#include <QString>
#include <vector>
#include <QDebug>


class Person {
protected:
    int id;
    QString fullName;

public:
    Person(int id, QString name);
    virtual ~Person();

    int getId() const;
    QString getFullName() const;

    virtual QString getRoleInfo() const = 0;
};


class Trainer : public Person {
private:
    QString specialization;

public:
    Trainer(int id, QString name, QString spec);
    ~Trainer() override;

    QString getSpecialization() const;
    QString getRoleInfo() const override;
};

class Client : public Person {
private:
    QString phone;

public:
    Client(int id, QString name, QString phone);
    ~Client() override;

    QString getPhone() const;
    QString getRoleInfo() const override;

    friend QDebug operator<<(QDebug dbg, const Client& client);
};

class FitnessService {
private:
    int id;
    QString name;
    double price;
    Trainer* trainer;
    std::vector<Client*> enrolledClients;

public:
    FitnessService(int id, QString name, double price, Trainer* trainer);
    ~FitnessService();

    int getId() const;
    QString getName() const;
    double getPrice() const;
    Trainer* getTrainer() const;

    void addClient(Client* client);
    int getEnrolledCount() const;

    friend void applyDiscount(FitnessService& service, double discountPercent);
};

#endif // CLASSES_H
