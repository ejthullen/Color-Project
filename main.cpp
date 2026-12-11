#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
using namespace std;

// this is a struct to store our sub-colors for the different color blindness types within our larger Color class
struct subColor {
  int red;
  int green;
  int blue;
};

// this function is given the results of the color blindness calculation and makes sure that the values make sense. if the values are over 255, they become 255, if they are less than zero, they become 0, and they are rounded to the nearest integer.
int rounded(double num) {
  num = round(num);
  if (num > 255) {
    num = 255;
  } else if (num < 0) {
    num = 0;
  }
  return num;
}

// this is the class that we will store colors in with structs for each color-blindess correction
class Color {
public:
  subColor normal;
  subColor protanomaly;
  subColor protanopia;
  subColor deuteranomaly;
  subColor deuteranopia;
  subColor tritanomaly;
  subColor tritanopia;
  subColor monochrome;
  Color(int red, int green, int blue) {
    normal.red = red;
    normal.green = green;
    normal.blue = blue;
    protanomaly.red = rounded((red * 0.385450) + (green * 0.769005) + (blue * -0.154455));
    protanomaly.green = rounded((red * 0.100526) + (green * 0.829802) + (blue * 0.069673));
    protanomaly.blue = rounded((red * -0.007442) + (green * -0.022190) + (blue * 1.029632));
    protanopia.red = rounded((red * 0.152286) + (green * 1.052583) + (blue * -0.204868));
    protanopia.green = rounded((red * 0.114503) + (green * 0.786281) + (blue * 0.099216));
    protanopia.blue = rounded((red * -0.003882) + (green * -0.048116) + (blue * 1.051998));
    deuteranomaly.red = rounded((red * 0.498864) + (green * 0.674741) + (blue * -0.173604));
    deuteranomaly.green = rounded((red * 0.205199) + (green * 0.754872) + (blue * 0.039929));
    deuteranomaly.blue = rounded((red * -0.011131) + (green * 0.030969) + (blue * 0.980162));
    deuteranopia.red = rounded((red * 0.367322) + (green * 0.860646) + (blue * -0.227968));
    deuteranopia.green = rounded((red * 0.280085) + (green * 0.672501	) + (blue * 0.047413));
    deuteranopia.blue = rounded((red * -0.011820	) + (green * 0.042940) + (blue * 0.968881));
    tritanomaly.red = rounded((red * 1.104996) + (green * -0.046633) + (blue * -0.058363));
    tritanomaly.green = rounded((red * -0.032137) + (green * 0.971635) + (blue * 0.060503));
    tritanomaly.blue = rounded((red * 0.001336) + (green * 0.317922) + (blue * 0.680742));
    tritanopia.red = rounded((red * 1.255528) + (green * -0.076749) + (blue * -0.178779));
    tritanopia.green = rounded((red * -0.078411) + (green * 0.930809) + (blue * 0.147602));
    tritanopia.blue = rounded((red * 0.004733) + (green * 0.691367) + (blue * 0.303900));
    monochrome.red = rounded((red + green + blue) / 3 );
    monochrome.green = monochrome.red;
    monochrome.blue = monochrome.red;
  }
private:
};

// Variable Declaration

vector<string> hexColorVector;
vector<string> rawColorVector;
vector<Color> vectorOfColors;

vector<vector<int>> protanomaly0;
vector<vector<int>> protanomaly1;
vector<vector<int>> protanomaly2;
vector<vector<int>> protanopia0;
vector<vector<int>> protanopia1;
vector<vector<int>> protanopia2;
vector<vector<int>> deuteranomaly0;
vector<vector<int>> deuteranomaly1;
vector<vector<int>> deuteranomaly2;
vector<vector<int>> deuteranopia0;
vector<vector<int>> deuteranopia1;
vector<vector<int>> deuteranopia2;
vector<vector<int>> tritanomaly0;
vector<vector<int>> tritanomaly1;
vector<vector<int>> tritanomaly2;
vector<vector<int>> tritanopia0;
vector<vector<int>> tritanopia1;
vector<vector<int>> tritanopia2;
vector<vector<int>> monochrome0;
vector<vector<int>> monochrome1;
vector<vector<int>> monochrome2;
vector<vector<int>> normal0;
vector<vector<int>> normal1;
vector<vector<int>> normal2;

// this function takes a string with spaces and makes it a vector of strings
vector<string> stringToVec(string colorstring) {
    string color;
    vector<string> colorvector;
    istringstream stream(colorstring);
    while(stream >> color) {
        colorvector.push_back(color);
    }
    return colorvector;
}

// this function takes a string of a number from 999 to 0 and makes it 3 digits without changing it's value
void padrgb(string &str){
    if (str.length() == 1) {
      str = "00" + str;  
    } else if (str.length() == 2) {
        str = "0" + str;
    }
}

// this function takes a vector of hex values and turns it into a vector of rgb values
vector<string> hexToRGB(vector<string> hexvec) {
    vector<string> output;
    for (string hex: hexvec) {
        string r = to_string(stoul(hex.substr(1, 2), nullptr, 16));
        string g = to_string(stoul(hex.substr(3, 2), nullptr, 16));
        string b = to_string(stoul(hex.substr(5, 2), nullptr, 16));

        padrgb(r);
        padrgb(g);
        padrgb(b);

        output.push_back(r + g + b);
    }
    return output;
}

// this is a function that takes a vector of 9 character strings that represent rgb values and turns it into a vector of Colors
vector<Color> tocolorvector(vector<string> stringvector) {
  vector<Color> output;
  for (string color: stringvector) {
      int red = stoi(color.substr(0,3));
      int green = stoi(color.substr(3,3));
      int blue = stoi(color.substr(6,3));
      output.push_back(Color(red, green, blue));
  }
  return output;
}

//this function is given two subColors and returns one of four integers: 0 for imperceptible, 1 for barely perceptible, 2 for hard to distinguish, and 3 for no problem.
int distance(subColor one, subColor two) {
  double distance = sqrt(((one.red - two.red) * (one.red - two.red)) + ((one.green - two.green) * (one.green - two.green)) + ((one.blue - two.blue) * (one.blue - two.blue)));
  if (distance < 5) {
    return 0;
  } else if (distance < 10) {
    return 1;
  } else if (distance < 15) {
    return 2;
  } else {
    return 3;
  }
}

// this function takes a vector of Colors and sorts them into severity per color blindness type
void sortPairs() {

// protanomaly sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].protanomaly, vectorOfColors[j].protanomaly);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      protanomaly0.push_back(indeces);
    } else if (severity == 1) {
      protanomaly1.push_back(indeces);
    } else if (severity == 2) {
      protanomaly2.push_back(indeces);
    }
  }
}

// protanopia sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].protanopia, vectorOfColors[j].protanopia);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      protanopia0.push_back(indeces);
    } else if (severity == 1) {
      protanopia1.push_back(indeces);
    } else if (severity == 2) {
      protanopia2.push_back(indeces);
    }
  }
}

// deuteranomaly sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].deuteranomaly, vectorOfColors[j].deuteranomaly);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      deuteranomaly0.push_back(indeces);
    } else if (severity == 1) {
      deuteranomaly1.push_back(indeces);
    } else if (severity == 2) {
      deuteranomaly2.push_back(indeces);
    }
  }
  }

// deuteranopia sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].deuteranopia, vectorOfColors[j].deuteranopia);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      deuteranopia0.push_back(indeces);
    } else if (severity == 1) {
      deuteranopia1.push_back(indeces);
    } else if (severity == 2) {
      deuteranopia2.push_back(indeces);
    }
  }
}

// tritanomaly sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].tritanomaly, vectorOfColors[j].tritanomaly);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      tritanomaly0.push_back(indeces);
    } else if (severity == 1) {
      tritanomaly1.push_back(indeces);
    } else if (severity == 2) {
      tritanomaly2.push_back(indeces);
    }
  }
}

// tritanopia sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].tritanopia, vectorOfColors[j].tritanopia);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      tritanopia0.push_back(indeces);
    } else if (severity == 1) {
      tritanopia1.push_back(indeces);
    } else if (severity == 2) {
      tritanopia2.push_back(indeces);
    }
  }
}

// monochrome sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].monochrome, vectorOfColors[j].monochrome);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      monochrome0.push_back(indeces);
    } else if (severity == 1) {
      monochrome1.push_back(indeces);
    } else if (severity == 2) {
      monochrome2.push_back(indeces);
    }
  }
}

// normal sorting
for (int i = 0; i < static_cast<int>(vectorOfColors.size()); i++) {
  for (int j = i + 1; j < static_cast<int>(vectorOfColors.size()); j++) {
    int severity = distance(vectorOfColors[i].normal, vectorOfColors[j].normal);
    vector<int> indeces = {i, j};
    if (severity == 0) {
      normal0.push_back(indeces);
    } else if (severity == 1) {
      normal1.push_back(indeces);
    } else if (severity == 2) {
      normal2.push_back(indeces);
    }
  }
}
}


int main() {
    ifstream configreader("config.yaml");
    string inputFormat = "hexadecimal";
    string inputType = "console";
    string colorString;
    string filename;

    // my little header
    cout << "--------------------------------------------------" << endl << "Welcome To Eli Thullen's Color Vision Project: v03" << endl << "--------------------------------------------------" << endl << endl;
   
   // this section reads the config file and assigns values to the variables inputFormat and inputType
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

    // this section checks for invalid values in the config, and if found, will use the default values instead
    if (!(inputFormat == "hexadecimal") && !(inputFormat == "rgb")){
        cout << "WARNING: invalid config value for input_format, using default value (hexadecimal)." << endl;
        inputFormat = "hexadecimal";
    }
    if (!(inputType == "console") && !(inputType == "file")){
        cout << "WARNING: invalid config value for input_type, using default value (console)." << endl;
        inputType = "console";
    }

    // this section will prompt for and then store the color values to be compared if inputType is "console"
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

    // this section will prompt for and then store the colors from a file if inputType is "file"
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

    // this calls the hexToRGB to make sure that after this point every rawColorVector is a vector of strings of 9-digit rgb values 
    if (inputFormat == "hexadecimal") {
        rawColorVector = hexToRGB(hexColorVector);
    }

    // this officially turns our rawColorVector into a vector of Colors with all kinds of color blindness included
    vectorOfColors = tocolorvector(rawColorVector);

    // this call the sort function that is defined outside of main, I realize now that this means I probrably could have just done this process in main, but this is fine too i guess
    sortPairs();

  // this is the output code for if the input format was Hexadecimal
    if (inputFormat == "hexadecimal") {
      cout << "--------------------SUMMARY--------------------" << endl;
      if (normal0.size() == 0 && normal1.size() == 0 && normal2.size() == 0 && protanomaly0.size() == 0 && protanomaly1.size() == 0 && protanomaly2.size() == 0 && protanopia0.size() == 0 && protanopia1.size() == 0 && protanopia2.size() == 0 && deuteranomaly0.size() == 0 && deuteranomaly1.size() == 0 && deuteranomaly2.size() == 0 && deuteranopia0.size() == 0 && deuteranopia1.size() == 0 && deuteranopia2.size() == 0 && tritanomaly0.size() == 0 && tritanomaly1.size() == 0 && tritanomaly2.size() == 0 && tritanopia0.size() == 0 && tritanopia1.size() == 0 && tritanopia2.size() == 0 && monochrome0.size() == 0 && monochrome1.size() == 0 && monochrome2.size() == 0) {
        cout << "None of the colors you inputted are problematically close to any other colors, even across all types of color blindness." << endl;
      }
      // this is the block for the normal pairs
      if (normal0.size() > 0 || normal1.size() > 0 || normal2.size() > 0) {
        cout << "NORMAL-----------------------------------------"<< endl;
        if(normal2.size() > 0) {
          cout << "The average person will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: normal2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(normal1.size() > 0) {
          cout << "The average person will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: normal1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(normal0.size() > 0) {
          cout << "The average person will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: normal0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the protanomaly pairs
      if (protanomaly0.size() > 0 || protanomaly1.size() > 0 || protanomaly2.size() > 0) {
        cout << "PROTANOMALY------------------------------------"<< endl;
        if(protanomaly2.size() > 0) {
          cout << "A person struggling with Protanomaly will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: protanomaly2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(protanomaly1.size() > 0) {
          cout << "A person struggling with Protanomaly will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanomaly1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(protanomaly0.size() > 0) {
          cout << "A person struggling with Protanomaly will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanomaly0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the protanopia pairs
      if (protanopia0.size() > 0 || protanopia1.size() > 0 || protanopia2.size() > 0) {
        cout << "PROTANOPIA-------------------------------------"<< endl;
        if(protanopia2.size() > 0) {
          cout << "A person struggling with Protanopia will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: protanopia2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(protanopia1.size() > 0) {
          cout << "A person struggling with Protanopia will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanopia1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(protanopia0.size() > 0) {
          cout << "A person struggling with Protanopia will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanopia0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the deuteranomaly pairs
      if (deuteranomaly0.size() > 0 || deuteranomaly1.size() > 0 || deuteranomaly2.size() > 0) {
        cout << "DEUTERANOMALY----------------------------------"<< endl;
        if(deuteranomaly2.size() > 0) {
          cout << "A person struggling with Deuteranomaly will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: deuteranomaly2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(deuteranomaly1.size() > 0) {
          cout << "A person struggling with Deuteranomaly will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranomaly1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(deuteranomaly0.size() > 0) {
          cout << "A person struggling with Deuteranomaly will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranomaly0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the deuteranopia pairs
      if (deuteranopia0.size() > 0 || deuteranopia1.size() > 0 || deuteranopia2.size() > 0) {
        cout << "DEUTERANOPIA-----------------------------------"<< endl;
        if(deuteranopia2.size() > 0) {
          cout << "A person struggling with Deuteranopia will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: deuteranopia2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(deuteranopia1.size() > 0) {
          cout << "A person struggling with Deuteranopia will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranopia1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(deuteranopia0.size() > 0) {
          cout << "A person struggling with Deuteranopia will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranopia0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the tritanomaly pairs
      if (tritanomaly0.size() > 0 || tritanomaly1.size() > 0 || tritanomaly2.size() > 0) {
        cout << "TRITANOMALY------------------------------------"<< endl;
        if(tritanomaly2.size() > 0) {
          cout << "A person struggling with Tritanomaly will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: tritanomaly2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(tritanomaly1.size() > 0) {
          cout << "A person struggling with Tritanomaly will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanomaly1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(tritanomaly0.size() > 0) {
          cout << "A person struggling with Tritanomaly will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanomaly0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the tritanopia pairs
      if (tritanopia0.size() > 0 || tritanopia1.size() > 0 || tritanopia2.size() > 0) {
        cout << "TRITANOPIA-------------------------------------"<< endl;
        if(tritanopia2.size() > 0) {
          cout << "A person struggling with Tritanopia will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: tritanopia2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(tritanopia1.size() > 0) {
          cout << "A person struggling with Tritanopia will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanopia1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(tritanopia0.size() > 0) {
          cout << "A person struggling with Tritanopia will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanopia0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the monochrome pairs
      if (monochrome0.size() > 0 || monochrome1.size() > 0 || monochrome2.size() > 0) {
        cout << "MONOCHROMACY-----------------------------------"<< endl;
        if(monochrome2.size() > 0) {
          cout << "A person struggling with Monochromacy will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: monochrome2) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(monochrome1.size() > 0) {
          cout << "A person struggling with Monochromacy will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: monochrome1) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
        if(monochrome0.size() > 0) {
          cout << "A person struggling with Monochromacy will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: monochrome0) {
            cout << hexColorVector[pair[0]] << " and " << hexColorVector[pair[1]] << endl;
          }
        }
      }
    }

    // this is the output code for if the input format was RGB
    if (inputFormat == "rgb") {
      cout << "--------------------SUMMARY--------------------" << endl;
      if (normal0.size() == 0 && normal1.size() == 0 && normal2.size() == 0 && protanomaly0.size() == 0 && protanomaly1.size() == 0 && protanomaly2.size() == 0 && protanopia0.size() == 0 && protanopia1.size() == 0 && protanopia2.size() == 0 && deuteranomaly0.size() == 0 && deuteranomaly1.size() == 0 && deuteranomaly2.size() == 0 && deuteranopia0.size() == 0 && deuteranopia1.size() == 0 && deuteranopia2.size() == 0 && tritanomaly0.size() == 0 && tritanomaly1.size() == 0 && tritanomaly2.size() == 0 && tritanopia0.size() == 0 && tritanopia1.size() == 0 && tritanopia2.size() == 0 && monochrome0.size() == 0 && monochrome1.size() == 0 && monochrome2.size() == 0 ) {
        cout << "None of the colors you inputted are problematically close to any other colors, even across all types of color blindness." << endl;
      }
      // this is the block for the normal pairs
      if (normal0.size() > 0 || normal1.size() > 0 || normal2.size() > 0) {
        cout << "NORMAL-----------------------------------------"<< endl;
        if(normal2.size() > 0) {
          cout << "The average person will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: normal2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(normal1.size() > 0) {
          cout << "The average person will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: normal1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(normal0.size() > 0) {
          cout << "The average person will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: normal0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the protanomaly pairs
      if (protanomaly0.size() > 0 || protanomaly1.size() > 0 || protanomaly2.size() > 0) {
        cout << "PROTANOMALY------------------------------------"<< endl;
        if(protanomaly2.size() > 0) {
          cout << "A person struggling with Protanomaly will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: protanomaly2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(protanomaly1.size() > 0) {
          cout << "A person struggling with Protanomaly will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanomaly1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(protanomaly0.size() > 0) {
          cout << "A person struggling with Protanomaly will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanomaly0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the protanopia pairs
      if (protanopia0.size() > 0 || protanopia1.size() > 0 || protanopia2.size() > 0) {
        cout << "PROTANOPIA-------------------------------------"<< endl;
        if(protanopia2.size() > 0) {
          cout << "A person struggling with Protanopia will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: protanopia2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(protanopia1.size() > 0) {
          cout << "A person struggling with Protanopia will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanopia1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(protanopia0.size() > 0) {
          cout << "A person struggling with Protanopia will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: protanopia0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the deuteranomaly pairs
      if (deuteranomaly0.size() > 0 || deuteranomaly1.size() > 0 || deuteranomaly2.size() > 0) {
        cout << "DEUTERANOMALY----------------------------------"<< endl;
        if(deuteranomaly2.size() > 0) {
          cout << "A person struggling with Deuteranomaly will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: deuteranomaly2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(deuteranomaly1.size() > 0) {
          cout << "A person struggling with Deuteranomaly will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranomaly1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(deuteranomaly0.size() > 0) {
          cout << "A person struggling with Deuteranomaly will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranomaly0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the deuteranopia pairs
      if (deuteranopia0.size() > 0 || deuteranopia1.size() > 0 || deuteranopia2.size() > 0) {
        cout << "DEUTERANOPIA-----------------------------------"<< endl;
        if(deuteranopia2.size() > 0) {
          cout << "A person struggling with Deuteranopia will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: deuteranopia2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(deuteranopia1.size() > 0) {
          cout << "A person struggling with Deuteranopia will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranopia1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(deuteranopia0.size() > 0) {
          cout << "A person struggling with Deuteranopia will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: deuteranopia0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the tritanomaly pairs
      if (tritanomaly0.size() > 0 || tritanomaly1.size() > 0 || tritanomaly2.size() > 0) {
        cout << "TRITANOMALY------------------------------------"<< endl;
        if(tritanomaly2.size() > 0) {
          cout << "A person struggling with Tritanomaly will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: tritanomaly2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(tritanomaly1.size() > 0) {
          cout << "A person struggling with Tritanomaly will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanomaly1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(tritanomaly0.size() > 0) {
          cout << "A person struggling with Tritanomaly will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanomaly0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the tritanopia pairs
      if (tritanopia0.size() > 0 || tritanopia1.size() > 0 || tritanopia2.size() > 0) {
        cout << "TRITANOPIA-------------------------------------"<< endl;
        if(tritanopia2.size() > 0) {
          cout << "A person struggling with Tritanopia will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: tritanopia2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(tritanopia1.size() > 0) {
          cout << "A person struggling with Tritanopia will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanopia1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(tritanopia0.size() > 0) {
          cout << "A person struggling with Tritanopia will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: tritanopia0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }

      // this is the block for the monochrome pairs
      if (monochrome0.size() > 0 || monochrome1.size() > 0 || monochrome2.size() > 0) {
        cout << "MONOCHROMACY-----------------------------------"<< endl;
        if(monochrome2.size() > 0) {
          cout << "A person struggling with Monochromacy will have difficulty distinguishing these color pair(s):" << endl;
          for (vector<int> pair: monochrome2) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(monochrome1.size() > 0) {
          cout << "A person struggling with Monochromacy will barely be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: monochrome1) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
        if(monochrome0.size() > 0) {
          cout << "A person struggling with Monochromacy will not be able to distinguish these color pair(s):" << endl;
          for (vector<int> pair: monochrome0) {
            cout << rawColorVector[pair[0]] << " and " << rawColorVector[pair[1]] << endl;
          }
        }
      }
    } 
}

// finis.


    
 