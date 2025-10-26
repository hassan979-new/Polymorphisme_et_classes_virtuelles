#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include <memory>    //pointeur
#include <sstream>   //pour diviser les phrases
#include <algorithm> //basique alghorithmes
using namespace std;

class Plugin
{
public:
    virtual string nom() const = 0;
    virtual string traiter(const string &texte) = 0;
    virtual ~Plugin() = default;

    static unique_ptr<Plugin> creePlugin(const string &type);
};

class CorrecteurOrthographique : public Plugin
{
    string nom() const override
    {
        return "Correcteur Orthographique";
    }

    string traiter(const string &texte) override
    {
        string resultat = texte;
        size_t pos;

        if ((pos = resultat.find("bonjor")) != string::npos) // npos = n'est pas trouver
        {
            resultat.replace(pos, 6, "bonjour");
        }
        if ((pos = resultat.find("mercie")) != string::npos) // npos = n'est pas trouver
        {
            resultat.replace(pos, 6, "merci");
        }
        if ((pos = resultat.find("mensio")) != string::npos) // npos = n'est pas trouver
        {
            resultat.replace(pos, 6, "monsieur");
        }
        if ((pos = resultat.find("Binvonie")) != string::npos) // npos = n'est pas trouver
        {
            resultat.replace(pos, 8, "Bienvenue");
        }

        return resultat;
    }
};

class TraducteurAnglais : public Plugin
{
public:
    string nom() const override
    {
        return "Traducteur Anglais";
    }

    string traiter(const string &texte) override
    {
        string resultat = texte;
        size_t pos;
        if ((pos = resultat.find("bonjour")) != string::npos)
        {
            resultat.replace(pos, 7, "hello");
        }
        if ((pos = resultat.find("monsieur")) != string::npos)
        {
            resultat.replace(pos, 8, "sir");
        }
        if ((pos = resultat.find("Bienvenue")) != string::npos)
        {
            resultat.replace(pos, 9, "welcome");
        }
        return resultat;
    }
};

class AnalyseurStyle : public Plugin
{
public:
    std::string nom() const override
    {
        return "Analyseur de Style";
    }

    std::string traiter(const std::string &texte) override
    {
        std::istringstream iss(texte);
        std::string phrase;
        std::string resultat;
        bool tropLongue = false;

        while (std::getline(iss, phrase, '.'))
        {
            std::istringstream mots(phrase);
            int compteur = std::distance(std::istream_iterator<std::string>(mots),
                                         std::istream_iterator<std::string>());
            resultat += phrase;
            if (compteur > 15)
            {
                resultat += " [Phrase trop longue détectée]";
                tropLongue = true;
            }
            resultat += ". \n";
        }

        return resultat;
    }
};

unique_ptr<Plugin> Plugin::creePlugin(const std::string &type)
{
    if (type == "correcteur")
        return std::make_unique<CorrecteurOrthographique>();
    if (type == "traducteur")
        return std::make_unique<TraducteurAnglais>();
    if (type == "style")
        return std::make_unique<AnalyseurStyle>();
    return nullptr;
}

int main()
{
    string texte1 = "bonjor mensio";
    string texte2 = "Binvonie mensio";

    vector<string> types = {"correcteur", "traducteur", "style"};
    vector<unique_ptr<Plugin>> plugins;

    for (const auto &type : types)
    {
        auto plugin = Plugin::creePlugin(type);
        if (plugin)
            plugins.push_back(move(plugin));
    }

    for (const auto &plugin : plugins)
    {
        texte1 = plugin->traiter(texte1);
        texte2 = plugin->traiter(texte2);
        cout << endl
             << "phrase 1 : [" << plugin->nom() << "]" << endl
             << texte1 << endl;
        cout << "phrase 2 : [" << plugin->nom() << "]" << endl
             << texte2 << endl
             << endl;
    }

    string texte3 = "Under the silver hum of the streetlights, a forgotten notebook fluttered against the curb. Inside, the pages whispered half-finished sentences about time, dreams, and coffee stains that looked suspiciously like continents. Somewhere far away, a clock decided to tick slower, just to see if anyone would notice.Meanwhile, a cat named Algorithm watched the world refresh itself every few seconds, convinced that reality was nothing more than a poorly optimized loop.";

    texte3 = plugins[2]->traiter(texte3);
    cout << texte3 << endl;

    return 0;
}
