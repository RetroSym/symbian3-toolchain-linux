#ifndef S3QT_H
#define S3QT_H
#include <qobject.h>
#include <qstring.h>
#include <qthread.h>
#include <qwidget.h>

class Worker : public QThread
{
  Q_OBJECT
signals:
  void answer(int value, const QString& text);
protected:
  void run();
};

class Window : public QWidget
{
  Q_OBJECT
public:
  Window();
  int painted, ticks, value;
  QString text;
public slots:
  void tick();
  void onAnswer(int v, const QString& t);
  void finish();
protected:
  void paintEvent(QPaintEvent*);
};
#endif
