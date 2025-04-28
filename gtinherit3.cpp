#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Beverage {
private:
    string name;
    int volume;
    bool isChilled;

public:
    Beverage(string name, int volume, bool isChilled) {
        this->name=name;
        this->volume=volume;
        this->isChilled=isChilled;
    }
    string getName() { return name; }
    int getVolume() { return volume; }
    bool getIsChilled() { return isChilled; }
    bool isEmpty() { return volume==0; }
    string toString() {
        return name+" ("+to_string(volume)+"mL) "+(isChilled ? "is still chilled" : "is not chilled anymore");
    }
};

class Water : public Beverage {
private:
    string type;

public:
    Water(int volume, bool isChilled, string type) : Beverage("Water", volume, isChilled) { this->type=type; }
    Water(int volume, bool isChilled) : Beverage("Water", volume, isChilled) { this->type="Regular"; }
    string getType() { return type; }
    string toString() { return Beverage::toString()+" ["+type+"]"; }
};

class Beer : public Beverage {
private:
    double alcoholicContent;

public:
    Beer(int volume, bool isChilled, double alcoholicContent) : Beverage("Beer", volume, isChilled) {
        this->alcoholicContent=alcoholicContent;
    }
    double getAlcoholicContent() { return alcoholicContent; }
    string getType() {
        if(alcoholicContent<0.03) return "Flavored";
        else if(alcoholicContent<0.06) return "Regular";
        else return "Strong";
    }
    string toString() {
        return Beverage::toString()+" ("+to_string(alcoholicContent*100).substr(0,4)+"% alcoholic content) ["+getType()+"]";
    }
};

int main() {
    int inputWaterVolume;
    string inputWaterChilled;
    bool isWaterChilled;
    string inputSpecifyWaterType;
    string inputWaterType;

    cout<<"Enter water volume (mL): "; cin>>inputWaterVolume;
    cout<<"Is the water chilled? (yes/no): "; cin>>inputWaterChilled;
    isWaterChilled=(inputWaterChilled=="yes");

    cout<<"Do you want to specify water type? (yes/no): "; cin>>inputSpecifyWaterType;

    Water water(0,false);
    if(inputSpecifyWaterType=="yes") {
        cout<<"Enter water type (Purified, Regular, Distilled): "; cin>>inputWaterType;
        water=Water(inputWaterVolume,isWaterChilled,inputWaterType);
    } else {
        water=Water(inputWaterVolume,isWaterChilled);
    }

    cout<<endl<<"Water Details:"<<endl;
    cout<<water.toString()<<endl<<endl;

    int inputBeerVolume;
    string inputBeerChilled;
    bool isBeerChilled;
    double inputAlcoholicContent;

    cout<<"Enter beer volume (mL): "; cin>>inputBeerVolume;
    cout<<"Is the beer chilled? (yes/no): "; cin>>inputBeerChilled;
    isBeerChilled=(inputBeerChilled=="yes");

    cout<<"Enter alcohol content (e.g., 0.045 for 4.5%): "; cin>>inputAlcoholicContent;

    Beer beer(inputBeerVolume,isBeerChilled,inputAlcoholicContent);

    cout<<endl<<"Beer Details:"<<endl;
    cout<<fixed<<setprecision(1);
    cout<<"Beer ("<<beer.getVolume()<<"mL) "
        <<(beer.getIsChilled() ? "is still chilled" : "is not chilled anymore")
        <<" ("<<beer.getAlcoholicContent()*100<<"% alcoholic content) ["<<beer.getType()<<"]"<<endl;

    return 0;
}
