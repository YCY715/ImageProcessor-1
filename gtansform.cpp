#include "gtansform.h"
#include <QPixmap>
#include <Qpainter>
#include <QFileDialog>
#include <QMessageBox>

GTansform::GTansform(QWidget *parent)
    : QWidget(parent)
{
    saveButton = new QPushButton(QStringLiteral("儲存圖像"), this);
    mainLayout = new QHBoxLayout(this);
    leftLayout = new QVBoxLayout (this);
    mirrorGroup = new QGroupBox(QStringLiteral("鏡射"), this);
    groupLayout = new QVBoxLayout (mirrorGroup);
    hCheckBox = new QCheckBox (QStringLiteral("水平"), mirrorGroup);
    vCheckBox = new QCheckBox (QStringLiteral("垂直"), mirrorGroup);
    mirrorButton = new QPushButton (QStringLiteral("執行"),mirrorGroup);
    hCheckBox->setGeometry (QRect (13, 28, 87, 19));
    vCheckBox->setGeometry (QRect (13, 54, 87, 19));
    mirrorButton->setGeometry (QRect(13, 80, 93, 28));
    groupLayout->addWidget (hCheckBox);
    groupLayout->addWidget (vCheckBox);
    groupLayout->addWidget (mirrorButton);
    leftLayout->addWidget (mirrorGroup);
    leftLayout->addWidget(saveButton);
    rotateDial = new QDial(this);
    rotateDial->setNotchesVisible(true);
    vSpacer  =  new QSpacerItem (20, 58, QSizePolicy:: Minimum,QSizePolicy:: Expanding);

     leftLayout->addWidget (rotateDial);
    leftLayout->addItem(vSpacer);
    mainLayout->addLayout (leftLayout);

    inwin = new QLabel (this);
    inwin->setScaledContents(true);
    inwin->setSizePolicy (QSizePolicy:: Expanding, QSizePolicy:: Expanding);
    QPixmap *initPixmap= new QPixmap (300,200);
    initPixmap->fill(QColor (255,255,255));
    QPainter *paint = new QPainter(initPixmap);
    paint->setPen(*(new QColor(0,0,0)));
    paint->begin(initPixmap);
    paint->drawRect(15,15,60,40);
    paint->end();
    if(srcImg.isNull())
    {
        srcImg = initPixmap->toImage();
    }


    inwin->setPixmap (*initPixmap);
    mainLayout->addWidget (inwin);
    connect (mirrorButton, SIGNAL (clicked()),this, SLOT (mirroredImage()));
    connect (rotateDial, SIGNAL (valueChanged(int)), this, SLOT (rotatedImage()));
    connect(saveButton, SIGNAL(clicked()),
            this, SLOT(saveImage()));

}

GTansform::~GTansform()
{

}
void GTansform:: mirroredImage()
{
    bool H,V;
    if(srcImg.isNull())
        return;
    H = hCheckBox->isChecked();
    V = vCheckBox->isChecked();
    dstImg= srcImg.mirrored(H,V);
    inwin->setPixmap(QPixmap::fromImage(dstImg));
    srcImg = dstImg;
}
void GTansform:: rotatedImage()
{
    QTransform tran;
    int angle;
    if (srcImg.isNull())
        return;
    angle = rotateDial->value();
    tran.rotate (angle);
    dstImg = srcImg.transformed (tran);
    inwin->setPixmap (QPixmap:: fromImage (dstImg));

}
void GTansform::saveImage()
{
    if (dstImg.isNull()) {
        QMessageBox::warning(this,
                             QStringLiteral("錯誤"),
                             QStringLiteral("沒有可儲存的圖像"));
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("儲存圖像"),
        "",
        QStringLiteral("Images (*.png *.jpg *.bmp)")
        );

    if (fileName.isEmpty())
        return;

    if (!dstImg.save(fileName)) {
        QMessageBox::critical(this,
                              QStringLiteral("失敗"),
                              QStringLiteral("圖像儲存失敗"));
    }
}
