#include <QApplication>
#include <qdeclarativecomponent.h>
#include <qdeclarativeengine.h>
#include <qimage.h>
#include <QtGui/QPainter>
#include <qstringlist.h>
#include <qtimer.h>
#include <qvariant.h>
#include "s3qt.h"
#include "log.h"

void Worker::run() { msleep(50); emit answer(42, QString::fromUtf8("\xe2\x82\xac")); }

Window::Window() : painted(0), ticks(0), value(0) {}
void Window::tick() { ++ticks; update(); }
void Window::onAnswer(int v, const QString& t) { value = v; text = t; }
void Window::paintEvent(QPaintEvent*)
{
  ++painted;
  QPainter p(this);
  p.fillRect(rect(), Qt::darkGreen);
  p.setPen(Qt::white);
  p.drawText(rect(), Qt::AlignCenter, QString("Qt %1\nframe %2").arg(qVersion()).arg(painted));
}

void Window::finish()
{
  Check("qt timer and event loop", ticks >= 10);
  Check("qt painting", painted >= 5);
  Check("qt signal from a thread", value == 42 && text == QString(QChar(0x20ac)));
  QImage img(20, 20, QImage::Format_ARGB32);
  img.fill(0);
  { QPainter p(&img); p.fillRect(5, 5, 10, 10, Qt::red); }
  Check("qt QImage and QPainter", img.pixel(10, 10) == 0xffff0000 && img.pixel(1, 1) == 0);
  QStringList l = QString("b,a,c").split(',');
  l.sort();
  Check("qt QString and lists", l.join("") == "abc");
  QDeclarativeEngine engine;
  QDeclarativeComponent c(&engine);
  c.setData("import QtQuick 1.0\nItem { property int n: 6 * 7 }", QUrl());
  QObject* o = c.create();
  if (!o)
    Log(c.errorString().toUtf8().constData());
  Check("qt QML", o && o->property("n").toInt() == 42);
  delete o;
  qApp->exit(Failures());
}

int main(int argc, char** argv)
{
  Log("   qt main reached");
  QApplication app(argc, argv);
  Log((QByteArray("Qt ") + qVersion()).constData());
  Window w;
  QTimer t;
  QObject::connect(&t, SIGNAL(timeout()), &w, SLOT(tick()));
  t.start(100);
  Worker k;
  QObject::connect(&k, SIGNAL(answer(int,QString)), &w, SLOT(onAnswer(int,QString)));
  k.start();
  QTimer::singleShot(3000, &w, SLOT(finish()));
  w.showFullScreen();
  int r = app.exec();
  k.wait();
  return r;
}
