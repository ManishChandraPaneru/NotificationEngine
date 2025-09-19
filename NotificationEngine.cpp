#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class INotification
{
public:
  virtual string getContent() = 0;
  virtual ~INotification() {};
};

class SimpleNotification : public INotification
{
private:
  string text;

public:
  SimpleNotification(const string &text)
  {
    this->text = text;
  }

  string getContent() override
  {
    return text;
  }
};

class INotificationDecorator : public INotification
{
protected:
  INotification *noti;

public:
  INotificationDecorator(INotification *noti)
  {
    this->noti = noti;
  }

  virtual ~INotificationDecorator()
  {
    delete this->noti;
  }
};

class TimeStampDecorator : public INotificationDecorator
{
public:
  TimeStampDecorator(INotification *n) : INotificationDecorator(n) {};

  string getContent() override
  {
    return "[2025-09-13]" + noti->getContent();
  }
};

class SignatureDecorator : public INotificationDecorator
{
public:
  SignatureDecorator(INotification *n) : INotificationDecorator(n) {};

  string getContent() override
  {
    return "Manish Paneru" + noti->getContent();
  }
};

class IObserver
{
public:
  virtual void update() = 0;
  virtual ~IObserver() {};
};

class IObservable
{
public:
  virtual void addObserver(IObserver *observer) = 0;
  virtual void removeObserver(IObserver *observer) = 0;
  virtual void notify() = 0;
  virtual ~IObservable() {};
};

// Concrete Observer Classes
class EmailNotifier : public IObserver
{
public:
  void update() override
  {
    cout << "Email notification sent!" << endl;
  }
};

class SMSNotifier : public IObserver
{
public:
  void update() override
  {
    cout << "SMS notification sent!" << endl;
  }
};

class SlackNotifier : public IObserver
{
public:
  void update() override
  {
    cout << "Slack notification sent!" << endl;
  }
};

class NotificationObservable : public IObservable
{
private:
  vector<IObserver *> observers;
  INotification *currentNotification;

public:
  NotificationObservable()
  {
    currentNotification = nullptr;
  }

  ~NotificationObservable()
  {
    // Don't delete currentNotification here as it might be managed elsewhere
  }

  void addObserver(IObserver *observer) override
  {
    observers.push_back(observer);
  }

  void removeObserver(IObserver *observer) override
  {
    observers.erase(remove(observers.begin(), observers.end(), observer), observers.end());
  }

  void notify() override
  {
    for (size_t i = 0; i < observers.size(); i++)
    {
      observers[i]->update();
    }
  }

  void setNotification(INotification *notification)
  {
    currentNotification = notification;
    cout << "\nBroadcasting notification: " << currentNotification->getContent() << endl;
    notify();
  }

  INotification *getCurrentNotification()
  {
    return currentNotification;
  }
};

int main()
{
  cout << "=== NOTIFICATION ENGINE DEMO ===" << endl;
  cout << "Demonstrating Decorator and Observer Design Patterns\n"
       << endl;

  cout << "DECORATOR PATTERN DEMO:" << endl;
  cout << "Building notification with multiple decorators...\n"
       << endl;

  INotification *notification = new SimpleNotification("signed this document.");
  cout << "Base notification: " << notification->getContent() << endl;

  notification = new TimeStampDecorator(notification);
  cout << "With timestamp: " << notification->getContent() << endl;

  notification = new SignatureDecorator(notification);
  cout << "With signature: " << notification->getContent() << endl;

  cout << "\nOBSERVER PATTERN DEMO:" << endl;
  cout << "Setting up notification observers...\n"
       << endl;

  NotificationObservable observable;
  EmailNotifier emailNotifier;
  SMSNotifier smsNotifier;
  SlackNotifier slackNotifier;

  observable.addObserver(&emailNotifier);
  observable.addObserver(&smsNotifier);
  observable.addObserver(&slackNotifier);

  cout << "Added 3 observers: Email, SMS, Slack" << endl;

  observable.setNotification(notification);

  cout << "\nRemoving SMS observer..." << endl;
  observable.removeObserver(&smsNotifier);

  INotification *newNotification = new SimpleNotification("New document uploaded.");
  newNotification = new TimeStampDecorator(newNotification);
  observable.setNotification(newNotification);

  delete notification;
  delete newNotification;

  cout << "\nDemo completed successfully!" << endl;
  return 0;
}