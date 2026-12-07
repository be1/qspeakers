#include <QDebug>
#include <QObject>

#include <cmath>

#include "system.h"

#define QLVented 7       /* common ported box resonance quality loss (now unused) */
#define QLBandpass 10000 /* common bandpass box quality loss (now unused) */

System::System(const Speaker* s, const SealedBox *b, unsigned int number) :
    speaker(s),
    box(b),
    type(BOX_SEALED),
    sibling(number)
{
}

System::System(const Speaker* s, const PortedBox *b, unsigned int number) :
    speaker(s),
    box(b),
    type(BOX_PORTED),
    sibling(number)
{
}

System::System(const Speaker* s, const BandPassBox *b, unsigned int number) :
    speaker(s),
    box(b),
    type(BOX_BANDPASS),
    sibling(number)
{
}

double System::response(double f)
{
    if (type == BOX_SEALED) {
        SealedBox *b = (SealedBox *)box;
        double vr = speaker->getVas() * sibling / b->getVolume();
        double qr = sqrt(vr + 1.0);
        double qtc = qr * speaker->getQts();
        double fb = qr * speaker->getFs();
        double fr = pow(f / fb, 2.0);
        double db = 10 * log10(pow(fr, 2.0) / (pow(fr - 1, 2.0) + fr/pow(qtc, 2.0)));
        return db;
    } else if (type == BOX_PORTED) {
        PortedBox *b = (PortedBox *)box;
        double A = pow(b->getResFreq() / speaker->getFs(), 2.0);
        double B = A / speaker->getQts() + b->getResFreq() / (b->getLossQualityFactor() * speaker->getFs() * speaker->getQts());
        double C = 1.0 + A + (speaker->getVas() * sibling / b->getBoxVolume()) + b->getResFreq() / (b->getLossQualityFactor() * speaker->getFs() * speaker->getQts());
        double D = 1.0 / speaker->getQts() + b->getResFreq() / (b->getLossQualityFactor() * speaker->getFs());
        double fn2 = pow(f / speaker->getFs(), 2.0);
        double fn4 = pow(fn2, 2.0);
        double db = 10 * log10(pow(fn4, 2.0) / (pow(fn4 - C * fn2 + A, 2.0) + fn2 * pow(D * fn2 - B, 2.0)));
        return db;
    } else {
        BandPassBox *b = (BandPassBox *)box;
        double A = pow(1.0 / (b->getPortedBoxResFreq()), 2.0) * pow(f, 4.0);
        double B = ((1 / b->getLossQualityFactor() + (speaker->getFs() / b->getPortedBoxResFreq()) / speaker->getQts()) / b->getPortedBoxResFreq()) * pow(f, 3.0);
        double C = (((1 + speaker->getVas() * sibling / b->getSealedBoxVolume() + speaker->getVas() * sibling / b->getPortedBoxVolume()) *
                     speaker->getFs() / b->getPortedBoxResFreq() + (1 / speaker->getQts()) / b->getLossQualityFactor()) * speaker->getFs() / b->getPortedBoxResFreq() + 1) * pow(f, 2.0);
        double D = ((1 / speaker->getQts() + (speaker->getFs() / b->getPortedBoxResFreq()) / b->getLossQualityFactor() * (speaker->getVas() * sibling / b->getSealedBoxVolume() + 1)) *
                    speaker->getFs()) * f;
        double E = (speaker->getVas() * sibling / b->getSealedBoxVolume() + 1) * pow(speaker->getFs(), 2);
        double G = A - C + E;
        double H = -B + D;
        double db = 20 * log10(pow(f, 2.0) / sqrt(pow(G, 2.0) + pow(H, 2.0)));
        return db;
    }
}

#if 0
// FIXME wrong computation
double System::impedance(double f)
{
    double w = 2. * M_PI * f;
    if (type == BOX_SEALED) {
        SealedBox *b = (SealedBox *)box;
        double cab = (b->getVolume() / AIR_RHO * pow(AIR_C, 2));
        double x = w * speaker->getMms() - 1. / (w * speaker->getCms()) - 1. / (w * cab);
        double zr = speaker->getRe() + (pow(speaker->getBL(), 2) * speaker->getRms()) / (pow(speaker->getRms(), 2) + pow(x, 2));
        double zi = w * speaker->getLe() - (pow(speaker->getBL(), 2) * x) / (pow(speaker->getRms(), 2) + pow(x, 2));
        return sqrt(pow(zr, 2) + pow(zi, 2));
    } else if (type == BOX_PORTED) {
        PortedBox *b = (PortedBox *)box;
        double cab = (b->getBoxVolume() / AIR_RHO * pow(AIR_C, 2));
        double map = AIR_RHO * b->getPortLen() / M_PI * pow(b->getPortDiam(), 2);
        double rap = 0.; /* no air resistance in port */
        double D = pow(rap, 2) + w * pow(map, 2);
        double G = rap / D;
        double H = w * cab - w * map / D;
        double rac = G / (pow(G, 2) + pow(H, 2));
        double xac = H / (pow(G, 2) + pow(H, 2));
        double rm = speaker->getRms() + rac / pow(speaker->getSd(), 2);
        double xm = w * speaker->getMms() - 1. / (w * speaker->getCms()) + xac / pow(speaker->getSd(), 2);
        double zr = speaker->getRe() + pow(speaker->getBL(), 2) * rm / (pow(rm, 2) + pow(xm, 2));
        double zi = w * speaker->getLe() - pow(speaker->getBL(), 2) * xm / (pow(rm, 2) + pow(xm, 2));
        return sqrt(pow(zr, 2) + pow(zi, 2));
    } else {
        return 0.;
    }
}
#endif

qreal System::render(QPainter *painter, const QRectF& area)
{
    QFont orig = painter->font();

    qreal textHeight = painter->fontMetrics().height();
    QTextOption option(Qt::AlignLeft);
    QRectF elementArea(area);

    QFont font;
    font.setPointSize(11);
    font.setBold(true);
    painter->setFont(font);

    elementArea.moveTop(elementArea.y() + textHeight / 2.);

    /* title */
    painter->drawText(elementArea, QObject::tr("Loudspeaker(s): ") + QString::number(sibling), option);
    elementArea.moveTop(elementArea.y() + textHeight);

    elementArea.setHeight(textHeight * 2 + 3 * textHeight / 2);
    speaker->render(painter, elementArea);

    elementArea.moveTop(elementArea.y() + elementArea.height());

    elementArea.moveTop(elementArea.y() + textHeight); /* blank line */
    QString boxstr = type == BOX_SEALED ? QObject::tr("sealed") : type == BOX_PORTED ? QObject::tr("ported") : QObject::tr("bandpass");
    painter->drawText(elementArea, QObject::tr("Enclosure: ") + boxstr, option);
    elementArea.moveTop(elementArea.y() + textHeight);
    box->render(painter, elementArea);

    painter->setFont(orig);

    return elementArea.y() + 3 * textHeight; /* next y */
}
