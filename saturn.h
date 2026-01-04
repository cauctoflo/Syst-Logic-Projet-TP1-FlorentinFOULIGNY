#ifndef SATURN_H
#define SATURN_H

#include <cmath>

double distance(const double x1, const double y1, const double x2, const double y2);

bool estDansEllipse(const double x, const double y,
                    const double x0, const double y0,
                    const double a, const double b);

bool estDansAnneau(const double x, const double y,
                   const double x0, const double y0,
                   const double a1, const double b1,
                   const double a2, const double b2);

bool estDansDemiAnneauGauche(const double x, const double y,
                             const double x0, const double y0,
                             const double a1, const double b1,
                             const double a2, const double b2);

bool estDansDemiAnneauDroit(const double x, const double y,
                            const double x0, const double y0,
                            const double a1, const double b1,
                            const double a2, const double b2);

double distanceElliptique(const double x, const double y,
                         const double x0, const double y0,
                         const double a, const double b);

double ombreInclinee(const double x, const double y,
                    const double x0, const double y0,
                    const double a, const double b,
                    const double p, const double q);

unsigned long creePixel(unsigned char r, unsigned char g, unsigned char b, unsigned char alpha = 255);

unsigned long alphaBlending(unsigned long couleur1, unsigned long couleur2, double alpha);

void extraitRGBA(unsigned long pixel, unsigned char& r, unsigned char& g, unsigned char& b, unsigned char& alpha);

#endif
