
/*
 * ArcticStock - Arctic Research Station Management System
 * Author: Badr Boufrikech
 * C++17
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <filesystem>
#include <cmath>
#include <limits>

using namespace std;

const string DATABASE = "database1.txt";
const string JOURNAL = "journal_bord.txt";

// Types de ressources
enum TypeRessource
{
    VITAL = 0,
    TECHNIQUE = 1,
    CONSOMMABLE = 2
};

// Structure representant une ressource
struct Ressource
{
    string nom;
    int quantite;
    TypeRessource type;

    union
    {
        int pression;
        double temperature;
    } spec;
};

// Enregistrement des operations avec date et heure
void enregistrerLog(const string& message)
{
    ofstream fichier(JOURNAL, ios::app);
    time_t maintenant = time(nullptr);

    if (fichier)
    {
        fichier << put_time(localtime(&maintenant),
                            "%Y-%m-%d %H:%M:%S")
                << " [LOG] " << message << '\n';
    }

    if (!fichier)
        cerr << "Attention : journal inaccessible.\n";
}

// Chargement dynamique des ressources
vector<Ressource> chargerDonnees(const string& nomFichier)
{
    ifstream fichier(nomFichier);

    if (!fichier)
        throw runtime_error("Impossible d'ouvrir " + nomFichier);

    vector<Ressource> ressources;
    string ligne;

    while (getline(fichier, ligne))
    {
        istringstream flux(ligne);

        if (flux >> ws && flux.eof())
            continue;

        Ressource r{};
        int type;

        if (!(flux >> r.nom >> r.quantite >> type) ||
            r.quantite < 0 || type < 0 || type > 2)
        {
            throw runtime_error("Ressource invalide : " + ligne);
        }

        r.type = static_cast<TypeRessource>(type);

        if (r.type == TECHNIQUE)
        {
            if (!(flux >> r.spec.temperature) ||
                !isfinite(r.spec.temperature))
            {
                throw runtime_error("Temperature invalide.");
            }
        }
        else
        {
            if (!(flux >> r.spec.pression) ||
                r.spec.pression < 0)
            {
                throw runtime_error("Pression invalide.");
            }
        }

        string surplus;

        if (flux >> surplus)
            throw runtime_error("Donnees supplementaires invalides.");

        ressources.push_back(r);
    }

    if (fichier.bad() || ressources.empty())
        throw runtime_error("Fichier vide ou erreur de lecture.");

    enregistrerLog("Chargement des donnees reussi.");

    return ressources;
}

// Sauvegarde permanente des ressources
void sauvegarderDonnees(const vector<Ressource>& ressources)
{
    const string temporaire = DATABASE + ".tmp";

    ofstream fichier(temporaire);

    if (!fichier)
        throw runtime_error("Sauvegarde impossible.");

    fichier << setprecision(numeric_limits<double>::max_digits10);

    for (const auto& r : ressources)
    {
        fichier << r.nom << ' '
                << r.quantite << ' '
                << r.type << ' ';

        if (r.type == TECHNIQUE)
            fichier << r.spec.temperature;
        else
            fichier << r.spec.pression;

        fichier << '\n';
    }

    fichier.close();

    if (!fichier)
        throw runtime_error("Erreur d'ecriture.");

    filesystem::rename(temporaire, DATABASE);
}

// Affichage de l'inventaire
void afficherRessources(const vector<Ressource>& ressources)
{
    cout << left
         << setw(8) << "INDEX"
         << setw(18) << "NOM"
         << setw(10) << "QTE"
         << setw(16) << "TYPE"
         << "SPEC\n";

    for (size_t i = 0; i < ressources.size(); ++i)
    {
        const auto& r = ressources[i];

        cout << setw(8) << i + 1
             << setw(18) << r.nom
             << setw(10) << r.quantite;

        if (r.type == TECHNIQUE)
        {
            cout << setw(16) << "TECHNIQUE"
                 << "Temp: " << r.spec.temperature;
        }
        else
        {
            cout << setw(16)
                 << (r.type == VITAL ? "VITAL" : "CONSOMMABLE")
                 << "Pres: " << r.spec.pression;
        }

        cout << '\n';
    }

    enregistrerLog("Affichage des ressources.");
}

// Tri croissant selon la quantite
void trierRessources(vector<Ressource>& ressources)
{
    sort(ressources.begin(), ressources.end(),
         [](const Ressource& a, const Ressource& b)
         {
             return a.quantite < b.quantite;
         });

    enregistrerLog("Inventaire trie par quantite.");

    afficherRessources(ressources);
}

// Consommation d'une ressource
void mettreAJourStock(Ressource* ressource, int quantite)
{
    if (quantite <= 0)
        throw runtime_error("Quantite strictement positive attendue.");

    if (quantite > ressource->quantite)
        throw runtime_error("Stock insuffisant.");

    ressource->quantite -= quantite;
}

// Validation des saisies utilisateur
int lireInt(const string& message)
{
    cout << message;

    string ligne;

    if (!getline(cin, ligne))
        throw runtime_error("Fin de saisie.");

    istringstream flux(ligne);

    int valeur;
    string surplus;

    if (!(flux >> valeur) || (flux >> surplus))
        throw runtime_error("Entier valide attendu.");

    return valeur;
}

// Affichage du menu principal
void afficherMenu()
{
    cout << "\n--- ARCTICSTOCK : MENU DE GESTION ---\n"
         << "1. Afficher les ressources\n"
         << "2. Consommer une ressource\n"
         << "3. Trier par quantite\n"
         << "4. Quitter\n";
}

// Programme principal
int main()
{
    vector<Ressource> ressources;

    try
    {
        ressources = chargerDonnees(DATABASE);
    }
    catch (const exception& e)
    {
        cerr << "Erreur critique : " << e.what() << '\n';

        enregistrerLog(e.what());

        return 1;
    }

    while (true)
    {
        afficherMenu();

        try
        {
            int choix = lireInt("Votre choix : ");

            switch (choix)
            {
                case 1:
                    afficherRessources(ressources);
                    break;

                case 2:
                {
                    afficherRessources(ressources);

                    int index = lireInt("Numero de la ressource : ");

                    if (index < 1 ||
                        static_cast<size_t>(index) > ressources.size())
                    {
                        throw runtime_error("Index invalide.");
                    }

                    int qte = lireInt("Quantite a consommer : ");

                    Ressource* r = &ressources[index - 1];

                    int ancienneQuantite = r->quantite;

                    mettreAJourStock(r, qte);

                    try
                    {
                        sauvegarderDonnees(ressources);
                    }
                    catch (...)
                    {
                        r->quantite = ancienneQuantite;
                        throw;
                    }

                    enregistrerLog(
                        "Consommation de " + to_string(qte) +
                        " unite(s) de " + r->nom
                    );

                    cout << "Stock mis a jour et sauvegarde.\n";

                    break;
                }

                case 3:
                    trierRessources(ressources);
                    break;

                case 4:
                    enregistrerLog("Fermeture du systeme.");
                    return 0;

                default:
                    throw runtime_error("Option invalide.");
            }
        }
        catch (const exception& e)
        {
            cerr << "Erreur : " << e.what() << '\n';

            enregistrerLog(
                string("Erreur operation : ") + e.what()
            );

            if (!cin)
                return 0;
        }
    }
}
