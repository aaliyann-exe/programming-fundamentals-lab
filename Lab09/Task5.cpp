//Aaliyan Amjad Reg#2603005
#include <iostream>
#include <string>
using namespace std;

int main() {

    string continents[7] = {"Asia", "Africa", "Europe", "North America", "South America", "Oceania", "Middle East"};

    string countries[7][4] = {
        {"Pakistan", "Japan", "China", "India"},
        {"Nigeria", "Egypt", "Morocco", "Ethiopia"},
        {"Italy", "France", "Spain", "Germany"},
        {"USA", "Mexico", "Canada", "Cuba"},
        {"Brazil", "Argentina", "Peru", "Colombia"},
        {"Australia", "New Zealand", "Fiji", "Papua New Guinea"},
        {"Turkey", "Iran", "Saudi Arabia", "Lebanon"}
    };

    string data[7][4][3] = {
        { {"Biryani", "Nihari", "Haleem"}, {"Sushi", "Ramen", "Rice Cake"}, {"Peking Duck", "Dumplings", "Manchurian"}, {"Butter Chicken", "Masala Dosa", "Palak Paneer"} },
        { {"Jollof Rice", "Suya", "Egusi Soup"}, {"Koshari", "Ful Medames", "Molokhia"}, {"Tagine", "Couscous", "Harira"}, {"Injera", "Doro Wat", "Tibs"} },
        { {"Pizza", "Pasta", "Risotto"}, {"Croissant", "Ratatouille", "Coq au Vin"}, {"Paella", "Tortilla", "Gazpacho"}, {"Bratwurst", "Pretzel", "Sauerbraten"} },
        { {"Burger", "Hot Dog", "Mac and Cheese"}, {"Tacos", "Enchiladas", "Tamales"}, {"Poutine", "Butter Tarts", "Nanaimo Bars"}, {"Ropa Vieja", "Cuban Sandwich", "Tostones"} },
        { {"Feijoada", "Pao de Queijo", "Coxinha"}, {"Asado", "Empanadas", "Milanesa"}, {"Ceviche", "Lomo Saltado", "Aji de Gallina"}, {"Bandeja Paisa", "Arepas", "Ajiaco"} },
        { {"Meat Pie", "Pavlova", "Lamingtons"}, {"Hangi", "Hokey Pokey", "Whitebait Fritters"}, {"Kokoda", "Lovo", "Rourou"}, {"Mumu", "Kaukau", "Sago"} },
        { {"Kebab", "Baklava", "Lahmacun"}, {"Chelo Kebab", "Ghormeh Sabzi", "Tahdig"}, {"Kabsa", "Mandi", "Jareesh"}, {"Hummus", "Tabbouleh", "Falafel"} }
    };

    for (int i = 0; i < 7; i++) {

        cout << "Continent: " << continents[i] << endl;

        for (int j = 0; j < 4; j++) {

            cout << "  Country: " << countries[i][j] << endl;
            cout << "    Dishes: ";

            for (int k = 0; k < 3; k++) {
                cout << data[i][j][k];
                if (k < 2)
                    cout << ", ";
            }
            cout << endl;

        }

        cout << endl;

    }

    return 0;

}
