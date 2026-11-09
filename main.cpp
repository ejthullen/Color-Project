#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

vector<string> stringToVec(string colorstring) {
    string color;
    vector<string> colorvector;
    istringstream stream(colorstring);
    while(stream >> color) {
        colorvector.push_back(color);
    }
    return colorvector;
}

vector<vector<int>> stringVecToVecVec(vector<string> vec) {
    vector<vector<int>> output;
    for (string rgb: vec){
        vector<int> color;
        color.push_back(stoi(rgb.substr(0, 3)));
        color.push_back(stoi(rgb.substr(3, 3)));
        color.push_back(stoi(rgb.substr(6, 3)));
        output.push_back(color);
    }
    return output;
}

string padrgb(string str){
    string output;
    if (str.length() == 1) {
      output = "00" + str;  
    } else if (str.length() == 2) {
        output = "0" + str;
    } else {
        output = str;
    }
    return output;
}


vector<string> hexToRGB(vector<string> hexvec) {
    vector<string> output;
    for (string hex: hexvec) {
        string r = to_string(stoul(hex.substr(1, 2), nullptr, 16));
        string g = to_string(stoul(hex.substr(3, 2), nullptr, 16));
        string b = to_string(stoul(hex.substr(5, 2), nullptr, 16));

        r = padrgb(r);
        g = padrgb(g);
        b = padrgb(b);

        output.push_back(r + g + b);
    }
    return output;
}

vector<vector<int>> todeuteranomaly(vector<vector<int>> raw) {
    vector<vector<int>> output;
    for (vector<int> color: raw){
        color[1] = color[1] / 2;
        output.push_back(color);
    }
    return output;
}

vector<vector<int>> todeuteranopia(vector<vector<int>> raw) {
    vector<vector<int>> output;
    for (vector<int> color: raw){
        color[1] = 0;
        output.push_back(color);
    }
    return output;
}

vector<vector<int>> totritanomaly(vector<vector<int>> raw) {
    vector<vector<int>> output;
    for (vector<int> color: raw){
        color[2] = color[2]/2;
        output.push_back(color);
    }
    return output;
}

vector<vector<int>> totritanopia(vector<vector<int>> raw) {
    vector<vector<int>> output;
    for (vector<int> color: raw){
        color[2] = 0;
        output.push_back(color);
    }
    return output;
}

vector<vector<int>> tomonochromacy(vector<vector<int>> raw) {
    vector<vector<int>> output;
    for (vector<int> color: raw){
        int average = (color[0] + color[1] + color[2]) / 3;
        color[0] = average;
        color[1] = average;
        color[2] = average;
        output.push_back(color);
    }
    return output;
}

int main() {
    ifstream configreader("config.yaml");
    string inputFormat = "hexadecimal";
    string inputType = "console";
    string colorString;
    string filename;
    vector<string> hexColorVector;
    vector<string> rawColorVector;
    vector<vector<int>> unfilteredColorVector;
    string colorBlindness = "none";
    vector<vector<int>> filteredColorVector;
    cout << "--------------------------------------------------" << endl << "Welcome To Eli Thullen's Color Vision Project: v02" << endl << "--------------------------------------------------" << endl << endl;
    if(!configreader.is_open()) {
        cout << "WARNING: config file not found, using default config." << endl;
    } else {
        int word = 1;
        string fig;
        while(configreader >> fig) {
            if (word == 2){
                inputFormat = fig;
            } else if (word == 4) {
                inputType = fig;
            }
            word++;
        }
    }
    if (!(inputFormat == "hexadecimal") && !(inputFormat == "rgb")){
        cout << "WARNING: invalid config value for input_format, using default value (hexadecimal)." << endl;
        inputFormat = "hexadecimal";
    }
    if (!(inputType == "console") && !(inputType == "file")){
        cout << "WARNING: invalid config value for input_type, using default value (console)." << endl;
        inputType = "console";
    }
    if (inputType == "console") {
        if (inputFormat == "hexadecimal"){
            cout << "Please input as many color values as you want using the hexadecimal convention and seperated by spaces like so: #32a852 #564a7d #a61c48" << endl;
            getline(cin, colorString);
            hexColorVector = stringToVec(colorString);
        } else {
            cout << "Please input as many color values as you want using the rgb convention and seperated by spaces between colors but not between values within colors like so: 142043239 194093139 001223143" << endl;
            getline(cin, colorString);
            rawColorVector = stringToVec(colorString);
        }

    } else {
        string color;
        cout << "Please input the relative file location of the file containing the colors to be compared using the formatting outlined in the README" << endl;
        cin >> filename;
        ifstream colorReader(filename);
        while (!colorReader.is_open()) {
            cout << "Invalid Filename. Try again:" << endl;
            cin >> filename;
            colorReader.open(filename);
        }
        if (inputFormat == "hexadecimal"){
            while (colorReader >> color) {
                hexColorVector.push_back(color);
            }
        } else {
            while (colorReader >> color) {
                rawColorVector.push_back(color);
            }

        }

    }

    if (inputFormat == "hexadecimal") {
        rawColorVector = hexToRGB(hexColorVector);
    }

    unfilteredColorVector = stringVecToVecVec(rawColorVector);

    cout << "What kind of color blindness would you like to account for? (deuteranomaly, deuteranopia, tritanomaly, tritanopia, monochromacy, or none):" << endl;
    cin >> colorBlindness;

    while (colorBlindness != "deuteranomaly" && colorBlindness != "deuteranopia" && colorBlindness != "tritanomaly" && colorBlindness != "tritanopia" && colorBlindness != "monochromacy" && colorBlindness != "none") {
        cout << "Invalid Input, please try again:" << endl;
        cin >> colorBlindness;
    }

    if (colorBlindness == "deuteranomaly") {
        filteredColorVector = todeuteranomaly(unfilteredColorVector);
    } else if (colorBlindness == "deuteranopia") {
        filteredColorVector = todeuteranopia(unfilteredColorVector);
    } else if (colorBlindness == "tritanomaly") {
        filteredColorVector = totritanomaly(unfilteredColorVector);
    } else if (colorBlindness == "tritanopia") {
        filteredColorVector = totritanopia(unfilteredColorVector);
    } else if (colorBlindness == "monochromacy") {
        filteredColorVector = tomonochromacy(unfilteredColorVector);
    } else {
        filteredColorVector = unfilteredColorVector;
    }

    cout<< "Results:" << endl;

    for (int i = 0; i < filteredColorVector.size(); i++) {
        for (int j = i + 1; j < filteredColorVector.size(); j++ ) {
            if (abs(filteredColorVector[i][0] - filteredColorVector[j][0]) < 50 && abs(filteredColorVector[i][1] - filteredColorVector[j][1]) < 50 && abs(filteredColorVector[i][2] - filteredColorVector[j][2]) < 50) {

                if (abs(filteredColorVector[i][0] - filteredColorVector[j][0]) < 20 && abs(filteredColorVector[i][1] - filteredColorVector[j][1]) < 20 && abs(filteredColorVector[i][2] - filteredColorVector[j][2]) < 20) {

                    if (filteredColorVector[i][0] == filteredColorVector[j][0] && filteredColorVector[i][1] == filteredColorVector[j][1] && filteredColorVector[i][2] == filteredColorVector[j][2]) {
                        if (inputFormat == "hexadecimal") {
                            cout << "the color " << hexColorVector[i] << " has a visual duplicate." << endl;
                        } else {
                            cout << "the color " << rawColorVector[i] << " has a visual duplicate."<< endl;
                        }
              } else {
                if (inputFormat == "hexadecimal") {
                            cout << "the color " << hexColorVector[i] << " and the color " << hexColorVector[j] << " are nearly indistinguishable."<< endl;
                        } else {
                            cout << "the color " << rawColorVector[i] << " and the color " << rawColorVector[j] << " are nearly indistinguishable."<< endl;
                        }
              }  
             } else {
               if (inputFormat == "hexadecimal") {
                            cout << "Watch out for the colors " << hexColorVector[i] << " and  " << hexColorVector[j] << ", they are very similar"<< endl;
                        } else {
                            cout << "Watch out for the colors " << rawColorVector[i] << " and  " << rawColorVector[j] << ", they are very similar"<< endl;
                        }
             }
            } else {
                if (inputFormat == "hexadecimal") {
                            cout << "the color " << hexColorVector[i] << " and the color " << hexColorVector[j] << " are easily distinguishable, and should have no problems."<< endl;
                        } else {
                            cout << "the color " << rawColorVector[i] << " and the color " << rawColorVector[j] << " are easily distinguishable, and should have no problems."<< endl;
                        }
            }
        }
    }   

}
