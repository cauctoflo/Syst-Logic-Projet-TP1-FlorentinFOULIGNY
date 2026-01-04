#include "saturn.h"

double distance(const double x1, const double y1, const double x2, const double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

bool estDansEllipse(const double x, const double y,
                    const double x0, const double y0,
                    const double a, const double b)
{
    double dx = x - x0;
    double dy = y - y0;
    return (dx * dx) / (a * a) + (dy * dy) / (b * b) <= 1.0;
}

bool estDansAnneau(const double x, const double y,
                   const double x0, const double y0,
                   const double a1, const double b1,
                   const double a2, const double b2)
{
    return !estDansEllipse(x, y, x0, y0, a1, b1) && estDansEllipse(x, y, x0, y0, a2, b2);
}

bool estDansDemiAnneauGauche(const double x, const double y,
                             const double x0, const double y0,
                             const double a1, const double b1,
                             const double a2, const double b2)
{
    return estDansAnneau(x, y, x0, y0, a1, b1, a2, b2) && (x < x0);
}

bool estDansDemiAnneauDroit(const double x, const double y,
                            const double x0, const double y0,
                            const double a1, const double b1,
                            const double a2, const double b2)
{
    return estDansAnneau(x, y, x0, y0, a1, b1, a2, b2) && (x >= x0);
}

double distanceElliptique(const double x, const double y,
                         const double x0, const double y0,
                         const double a, const double b)
{
    double dx = x - x0;
    double dy = y - y0;
    double f = (dx * dx) / (a * a) + (dy * dy) / (b * b) - 1.0;
    return fabs(f);
}

double ombreInclinee(const double x, const double y,
                    const double x0, const double y0,
                    const double a, const double b,
                    const double p, const double q)
{
    double dx = x - x0;
    double dy = y - y0;
    double u = p * dx + q * dy;
    double v = -q * dx + p * dy;
    return (u * u) / (a * a) + (v * v) / (b * b) - 1.0;
}

unsigned long creePixel(unsigned char r, unsigned char g, unsigned char b, unsigned char alpha)
{
    return (unsigned long)(alpha) << 24 | (unsigned long)(r) << 16 | (unsigned long)(g) << 8 | (unsigned long)(b);
}

unsigned long alphaBlending(unsigned long couleur1, unsigned long couleur2, double alpha)
{
    if (alpha < 0.0) alpha = 0.0;
    if (alpha > 1.0) alpha = 1.0;

    unsigned char r1, g1, b1, a1;
    unsigned char r2, g2, b2, a2;

    extraitRGBA(couleur1, r1, g1, b1, a1);
    extraitRGBA(couleur2, r2, g2, b2, a2);

    unsigned char r = (unsigned char)(alpha * r1 + (1.0 - alpha) * r2);
    unsigned char g = (unsigned char)(alpha * g1 + (1.0 - alpha) * g2);
    unsigned char b = (unsigned char)(alpha * b1 + (1.0 - alpha) * b2);
    unsigned char a = (unsigned char)(alpha * a1 + (1.0 - alpha) * a2);

    return creePixel(r, g, b, a);
}

void extraitRGBA(unsigned long pixel, unsigned char& r, unsigned char& g, unsigned char& b, unsigned char& alpha)
{
    alpha = (pixel >> 24) & 0xFF;
    r = (pixel >> 16) & 0xFF;
    g = (pixel >> 8) & 0xFF;
    b = pixel & 0xFF;
}
