#include "image.h"
#include "saturn.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

unsigned long interpole(unsigned long c1, unsigned long c2, double t)
{
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;

    unsigned char r1, g1, b1, a1;
    unsigned char r2, g2, b2, a2;

    extraitRGBA(c1, r1, g1, b1, a1);
    extraitRGBA(c2, r2, g2, b2, a2);

    unsigned char r = (unsigned char)((1-t) * r1 + t * r2);
    unsigned char g = (unsigned char)((1-t) * g1 + t * g2);
    unsigned char b = (unsigned char)((1-t) * b1 + t * b2);
    unsigned char a = (unsigned char)((1-t) * a1 + t * a2);

    return creePixel(r, g, b, a);
}

unsigned long couleurPlanete(double x, double y, double xCentre, double yCentre, double rayon,
                             double xTache, double yTache, double rayonTache)
{
    double dist = distance(x, y, xCentre, yCentre);
    double dx = x - xCentre;
    double dy = y - yCentre;

    unsigned long couleurJauneClair = creePixel(255, 240, 180, 255);
    unsigned long couleurOrangeClair = creePixel(255, 200, 100, 255);
    unsigned long couleurOrangeVif = creePixel(255, 140, 40, 255);
    unsigned long couleurRougeOrange = creePixel(235, 70, 15, 255);
    unsigned long couleurRougeFonce = creePixel(200, 30, 5, 255);

    double facteurDiagonal = (dx + dy + 2.0 * rayon) / (4.0 * rayon);
    double facteurRadial = dist / rayon;
    facteurRadial = facteurRadial * facteurRadial;
    double facteurGlobal = facteurDiagonal * 0.65 + facteurRadial * 0.35;

    unsigned long couleurBase;
    if (facteurGlobal < 0.35) {
        couleurBase = interpole(couleurJauneClair, couleurOrangeClair, facteurGlobal / 0.35);
    } else if (facteurGlobal < 0.6) {
        couleurBase = interpole(couleurOrangeClair, couleurOrangeVif, (facteurGlobal - 0.35) / 0.25);
    } else if (facteurGlobal < 0.85) {
        couleurBase = interpole(couleurOrangeVif, couleurRougeOrange, (facteurGlobal - 0.6) / 0.25);
    } else {
        couleurBase = interpole(couleurRougeOrange, couleurRougeFonce, (facteurGlobal - 0.85) / 0.15);
    }

    double distTache = distance(x, y, xTache, yTache);
    if (distTache < rayonTache) {
        unsigned long couleurTache = creePixel(255, 255, 250, 255);
        double alpha = 1.0 - (distTache / rayonTache);
        alpha = pow(alpha, 1.8);
        couleurBase = alphaBlending(couleurTache, couleurBase, alpha * 0.85);
    }

    return couleurBase;
}

unsigned long couleurAnneau(double x, double y, double xCentre, double yCentre,
                           double a1, double b1, double a2, double b2,
                           unsigned long couleurInt, unsigned long couleurExt)
{
    double distEll = distanceElliptique(x, y, xCentre, yCentre, (a1 + a2) / 2.0, (b1 + b2) / 2.0);
    double facteur = distEll / 0.3;
    facteur = std::max(0.0, std::min(1.0, facteur));
    return interpole(couleurInt, couleurExt, facteur);
}

bool estDevantPlanete(double x, double y, double xCentre, double yCentre, double rayon, double inclinaison)
{
    double dx = x - xCentre;
    double dxNorm = dx / rayon;
    if (fabs(dxNorm) > 1.0) return true;

    double hauteurSphere = sqrt(1.0 - dxNorm * dxNorm) * rayon;
    double yHautSphere = yCentre - hauteurSphere;
    double yBasSphere = yCentre + hauteurSphere;

    return (y < yHautSphere) || (y > yBasSphere);
}

int main()
{
    const int LARGEUR = 760;
    const int HAUTEUR = 428;

    unsigned long pixels[HAUTEUR][LARGEUR];

    srand(12345);

    const double xCentre = LARGEUR / 2.0;
    const double yCentre = HAUTEUR / 2.0;
    const double rayonSaturne = 118.0;

    const double xCentreTache = xCentre - rayonSaturne * 0.35;
    const double yCentreTache = yCentre - rayonSaturne * 0.35;
    const double rayonTache = rayonSaturne * 1.0;

    const double inclinaisonAnneaux = -0.15;

    const double a1_1 = 200.0, b1_1 = 50.0;
    const double a2_1 = 230.0, b2_1 = 58.0;
    const double a1_2 = 230.0, b1_2 = 58.0;
    const double a2_2 = 240.0, b2_2 = 60.0;
    const double a1_3 = 240.0, b1_3 = 60.0;
    const double a2_3 = 280.0, b2_3 = 70.0;
    const double a1_4 = 280.0, b1_4 = 70.0;
    const double a2_4 = 290.0, b2_4 = 72.0;
    const double a1_5 = 290.0, b1_5 = 72.0;
    const double a2_5 = 340.0, b2_5 = 85.0;

    const double x0Ombre = xCentre;
    const double y0Ombre = yCentre;
    const double aOmbre = rayonSaturne * 1.08;
    const double bOmbre = rayonSaturne * 0.46;
    const double angleOmbre = -0.22;
    const double pOmbre = cos(angleOmbre);
    const double qOmbre = sin(angleOmbre);

    const unsigned long couleurFond = creePixel(0, 0, 0, 255);
    const unsigned long anneau1Int = creePixel(255, 215, 145, 255);
    const unsigned long anneau1Ext = creePixel(250, 195, 125, 255);
    const unsigned long gap1Int = creePixel(100, 55, 25, 255);
    const unsigned long gap1Ext = creePixel(80, 40, 15, 255);
    const unsigned long anneau2Int = creePixel(255, 195, 115, 255);
    const unsigned long anneau2Ext = creePixel(250, 175, 95, 255);
    const unsigned long gap2Int = creePixel(110, 60, 28, 255);
    const unsigned long gap2Ext = creePixel(85, 45, 18, 255);
    const unsigned long anneau3Int = creePixel(250, 205, 135, 255);
    const unsigned long anneau3Ext = creePixel(245, 190, 120, 255);
    const unsigned long couleurNoir = creePixel(0, 0, 0, 255);

    for (int i = 0; i < HAUTEUR; ++i)
    {
        for (int j = 0; j < LARGEUR; ++j)
        {
            pixels[i][j] = couleurFond;
            int r = rand() % 2000;
            if (r < 1) pixels[i][j] = creePixel(255, 255, 255, 255);
            else if (r < 3) pixels[i][j] = creePixel(180, 200, 255, 255);
            else if (r < 6) pixels[i][j] = creePixel(220, 220, 230, 255);
            else if (r < 15) pixels[i][j] = creePixel(160, 160, 170, 255);
            else if (r < 28) pixels[i][j] = creePixel(80, 80, 90, 255);
        }
    }

    for (int i = 0; i < HAUTEUR; ++i)
    {
        for (int j = 0; j < LARGEUR; ++j)
        {
            double x = j;
            double y = i;

            bool dansUnAnneau = estDansAnneau(x, y, xCentre, yCentre, a1_1, b1_1, a2_5, b2_5);
            if (!dansUnAnneau) continue;

            bool devant = estDevantPlanete(x, y, xCentre, yCentre, rayonSaturne, inclinaisonAnneaux);
            if (devant) continue;

            if (estDansAnneau(x, y, xCentre, yCentre, a1_1, b1_1, a2_1, b2_1))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_1, b1_1, a2_1, b2_1, anneau1Int, anneau1Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_2, b1_2, a2_2, b2_2))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_2, b1_2, a2_2, b2_2, gap1Int, gap1Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_3, b1_3, a2_3, b2_3))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_3, b1_3, a2_3, b2_3, anneau2Int, anneau2Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_4, b1_4, a2_4, b2_4))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_4, b1_4, a2_4, b2_4, gap2Int, gap2Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_5, b1_5, a2_5, b2_5))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_5, b1_5, a2_5, b2_5, anneau3Int, anneau3Ext);

            double F = ombreInclinee(x, y, x0Ombre, y0Ombre, aOmbre, bOmbre, pOmbre, qOmbre);
            if (F <= 0.0)
            {
                double facteurOmbre = 0.70 + F * 0.15;
                facteurOmbre = std::min(0.80, std::max(0.55, facteurOmbre));
                pixels[i][j] = alphaBlending(couleurNoir, pixels[i][j], facteurOmbre);
            }
        }
    }

    for (int i = 0; i < HAUTEUR; ++i)
    {
        for (int j = 0; j < LARGEUR; ++j)
        {
            double x = j;
            double y = i;
            double dist = distance(x, y, xCentre, yCentre);
            if (dist <= rayonSaturne)
            {
                pixels[i][j] = couleurPlanete(x, y, xCentre, yCentre, rayonSaturne,
                                              xCentreTache, yCentreTache, rayonTache);
            }
        }
    }

    for (int i = 0; i < HAUTEUR; ++i)
    {
        for (int j = 0; j < LARGEUR; ++j)
        {
            double x = j;
            double y = i;

            bool dansUnAnneau = estDansAnneau(x, y, xCentre, yCentre, a1_1, b1_1, a2_5, b2_5);
            if (!dansUnAnneau) continue;

            bool devant = estDevantPlanete(x, y, xCentre, yCentre, rayonSaturne, inclinaisonAnneaux);
            if (!devant) continue;

            if (estDansAnneau(x, y, xCentre, yCentre, a1_1, b1_1, a2_1, b2_1))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_1, b1_1, a2_1, b2_1, anneau1Int, anneau1Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_2, b1_2, a2_2, b2_2))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_2, b1_2, a2_2, b2_2, gap1Int, gap1Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_3, b1_3, a2_3, b2_3))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_3, b1_3, a2_3, b2_3, anneau2Int, anneau2Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_4, b1_4, a2_4, b2_4))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_4, b1_4, a2_4, b2_4, gap2Int, gap2Ext);
            else if (estDansAnneau(x, y, xCentre, yCentre, a1_5, b1_5, a2_5, b2_5))
                pixels[i][j] = couleurAnneau(x, y, xCentre, yCentre, a1_5, b1_5, a2_5, b2_5, anneau3Int, anneau3Ext);

            double F = ombreInclinee(x, y, x0Ombre, y0Ombre, aOmbre, bOmbre, pOmbre, qOmbre);
            if (F <= 0.0)
            {
                double facteurOmbre = 0.70 + F * 0.15;
                facteurOmbre = std::min(0.80, std::max(0.55, facteurOmbre));
                pixels[i][j] = alphaBlending(couleurNoir, pixels[i][j], facteurOmbre);
            }
        }
    }

    OutilsCreationImage::creeImage("saturn.bmp", pixels, HAUTEUR);

    cout << "Image saturn.bmp generee avec succes !" << endl;

    return 0;
}
