#include <iostream>
#include <vector>
using namespace std;

class SortieAudio
{

public:
    virtual void ouvrir() = 0;

    virtual void jouer(const string &) = 0;

    virtual void fermer() = 0;

    virtual ~SortieAudio()
    {
        cout << "";
    };
};

class HautParleur : public SortieAudio
{
public:
    void ouvrir() override
    {
        cout << "Haut-Parleur connecté" << endl;
    }

    void jouer(const string &son) override
    {
        cout << "Haut-Parleur joue le son : " << son << endl;
    }

    void fermer() override
    {
        cout << "Heut-Parleur déconnecté" << endl;
    }

    ~HautParleur() override
    {
        cout << "Haut-Parleur liberer l'espace!" << endl;
    }
};

class CasqueBT : public SortieAudio
{
public:
    void ouvrir() override
    {
        cout << "Casque Bluetooth connecté" << endl;
    }

    void jouer(const string &son) override
    {
        cout << "Casque Bluetooth joue le son : " << son << endl;
    }

    void fermer() override
    {
        cout << "Casque Bluetooth déconnecté" << endl;
    }

    ~CasqueBT() override
    {
        cout << "Casque Bluetooth liberer l'espace!" << endl;
    }
};

class SortieHDMI : public SortieAudio
{
public:
    void ouvrir() override
    {
        cout << "Sortie HDMI connecté" << endl;
    }

    void jouer(const string &son) override
    {
        cout << "Sortie HDMI joue le son : " << son << endl;
    }

    void fermer() override
    {
        cout << "Sortie HDMI déconnecté" << endl;
    }

    ~SortieHDMI() override
    {
        cout << "Sortie HDMI liberer l'espace!" << endl;
    }
};

void tester(SortieAudio *sortie, const string &son)
{
    sortie->ouvrir();

    sortie->jouer(son);

    sortie->fermer();
}

int main(int argc, char const *argv[])
{
    vector<SortieAudio *> sorties;

    sorties.push_back(new HautParleur());
    sorties.push_back(new CasqueBT());
    sorties.push_back(new SortieHDMI());

    for (size_t i = 0; i < size(sorties); i++)
    {
        tester(sorties[i], "Happy");
        delete sorties[i];
        cout << endl;
    }
}
