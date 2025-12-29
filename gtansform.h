#ifndef GTANSFORM_H
#define GTANSFORM_H

#include <Qpainter>
#include <QWidget>
#include <QWidget>
#include <QLabel>
#include <QGroupBox>
#include <QCheckBox>
#include <QPushButton>
#include <QDial>
#include <QSpacerItem>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QImage>
class GTansform : public QWidget
{
    Q_OBJECT

public:
    GTansform(QWidget *parent = nullptr);
    ~GTansform();
    QLabel   *inwin;
    QGroupBox *mirrorGroup;
    QCheckBox  *hCheckBox;
    QCheckBox *vCheckBox;
    QPushButton *mirrorButton;
    QDial *rotateDial;
   QHBoxLayout *mainLayout;
    QVBoxLayout *groupLayout;
    QVBoxLayout *leftLayout;
     QSpacerItem *vSpacer;
    QImage  srcImg;
    QImage dstImg;
    QPushButton *saveButton;
private slots:
    void mirroredImage();
    void rotatedImage();
     void saveImage();






};
#endif // GTANSFORM_H
