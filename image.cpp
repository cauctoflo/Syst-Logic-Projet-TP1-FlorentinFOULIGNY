//
// Created by FOULIGNY Florentin on 04/01/2026.
//

#include "image.h"

const unsigned long OutilsCreationImage::TAILLE_HEADER = 14;
const unsigned long OutilsCreationImage::TAILLE_DIB = 56;
const unsigned long OutilsCreationImage::BI_CHAMPS_BITS = 3;

void OutilsCreationImage::creeBMPDIBHeader(iostream & f,
                                           const unsigned long largeurEnPixels,
                                           const unsigned long hauteurEnPixels,
                                           const unsigned long tailleTableauPixels,
                                           const unsigned long densiteHorizontale,
                                           const unsigned long densiteVerticale)
{
    ecritLittleEndian(f, TAILLE_DIB);
    ecritLittleEndian(f, largeurEnPixels);
    ecritLittleEndian(f, hauteurEnPixels);

    const unsigned short nombrePlans = 1;
    ecritLittleEndian(f, nombrePlans, 2);

    const unsigned short profondeurCouleur = 32;
    ecritLittleEndian(f, profondeurCouleur, 2);

    ecritLittleEndian(f, BI_CHAMPS_BITS);
    ecritLittleEndian(f, tailleTableauPixels);
    ecritLittleEndian(f, densiteHorizontale);
    ecritLittleEndian(f, densiteVerticale);

    const unsigned long nombreCouleursPalette = 0;
    ecritLittleEndian(f, nombreCouleursPalette);

    const unsigned long nombreCouleursImportantes = 0;
    ecritLittleEndian(f, nombreCouleursImportantes);

    const unsigned long masqueRouge = 0x00FF0000;
    ecritLittleEndian(f, masqueRouge);

    const unsigned long masqueVert = 0x0000FF00;
    ecritLittleEndian(f, masqueVert);

    const unsigned long masqueBleu = 0x000000FF;
    ecritLittleEndian(f, masqueBleu);

    const unsigned long masqueAlpha = 0xFF000000;
    ecritLittleEndian(f, masqueAlpha);
}

void OutilsCreationImage::creeTableauPixels1(iostream & f, const unsigned long pixels[],
                                             const unsigned long nombreLignes, const unsigned long nombreColonnes)
{
    for (unsigned long i = 0; i < nombreLignes; ++i)
    {
        const unsigned long * ligne = pixels + nombreColonnes * (nombreLignes - 1 - i);
        for (unsigned long j = 0; j < nombreColonnes; ++j)
        {
            ecritLittleEndian(f, ligne[j]);
        }
    }
}