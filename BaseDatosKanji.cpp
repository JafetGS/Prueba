#include <iostream>
#include <windows.h>
#include <vector>
#include <fstream>
#include <map>
#include <algorithm>
#include <limits>
#include <random>
#include <ctime>
#include <chrono>
#include <conio.h>
#include <cstdlib>
#include <cmath>
#include <locale>
#include <codecvt>
using namespace std;

struct Date{
    int year;
    int month;
    int day;
};

Date getCurrentDate() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);

    Date d;
    d.year = now->tm_year + 1900;
    d.month = now->tm_mon + 1;
    d.day = now->tm_mday;

    return d;
}

struct SeccionesJisho{
    string kanji;
    string hiragana;
    string definicion;
    string ejemplo;
    double cantWins;
    double cantTotal;
    double MMR;
    double result;
    string lastWin;
    Date date;
};

map<pair<pair<string, string>, int>, SeccionesJisho> jisho;
map<string, int> preguntasMAPA = {{"kanji", 1}, {"yomikata", 2}, {"hiragana", 2}, {"definicion", 3}, {"ejemplo", 4}};
string linea, kanji, hiragana, definicion, leccion, ejemplo, lastW;
double resulT, cantW, cantT, mmr;
Date fechaW;

struct estudio{
    string LG;
    string LM;
    int LC;
    bool acertado;
};

string quitarBOM(string s) {
    if (s.length() >= 3 &&
        (unsigned char)s[0] == 0xEF &&
        (unsigned char)s[1] == 0xBB &&
        (unsigned char)s[2] == 0xBF) {
        s.erase(0, 3);
    }
    return s;
}

int recibirSennal () {

    int tecla = _getch();

    while (tecla != 13 && tecla != 8 && tecla != 75 && tecla != 77) {
        tecla = _getch();
    }

    // 13 enter
    // 8 borrar
    // 75 izquierda
    // 77 derecha

    return tecla;
}

vector<estudio> buscarPorLeccion(vector<string> leccionBuscada) {
    
    vector<estudio> Leccion;

    for (int i = 0; i < leccionBuscada.size(); i++) {

        // cout << "DEBUG... " << leccionBuscada[i] << endl;
        bool encontrado = false;

        for (auto& elemento : jisho) {
            string leccion = elemento.first.first.first + elemento.first.first.second;


            // cout << ":" << leccionBuscada << ":" << leccion << ":" << endl;
            if (leccion == leccionBuscada[i]) { 
                // cout << "--- DEBUG --- " << leccion << endl;           
                Leccion.push_back({elemento.first.first.first, elemento.first.first.second, elemento.first.second, 0});
                encontrado = true;
            }
        }

        if (!encontrado) {
            cout << "No se encontraron kanjis para esa leccion.\n";
        }
    }

    return Leccion;
}

void leerArchivo (string nombreArchivo, string nombreLeccion) {
        // Abrir archivo
    ifstream archivo;
    archivo.open(nombreArchivo);

    if (!archivo.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo!!" << endl;
        return;
    }

    int counter = 0;
    getline(archivo, linea);
    while(getline(archivo, linea)) {
    // for (int i = 0; i < 5; i++) {

        // getline(archivo, linea);
        // cout << "--- DEBUG --- " << linea << endl;
        
        size_t pos1 = linea.find(',');
        size_t pos2 = linea.find(',', pos1 + 1);
        size_t pos3 = linea.find(',', pos2 + 1);
        size_t pos4 = linea.find(',', pos3 + 1);
        size_t pos5 = linea.find(',', pos4 + 1);
        size_t pos6 = linea.find(',', pos5 + 1);
        size_t pos7 = linea.find(',', pos6 + 1);
        size_t pos8 = linea.find(',', pos7 + 1);
        size_t pos9 = linea.find(',', pos8 + 1);

        string provisional;

        hiragana = linea.substr(0, pos1);
        if (hiragana == "") continue;
        
        provisional = linea.substr(pos1 + 1, pos2 - pos1 - 1);
            kanji = (provisional != "") ? provisional : "-";
        provisional = linea.substr(pos2 + 1, pos3 - pos2 - 1);
            definicion = (provisional != "") ? provisional : "-";
        provisional = linea.substr(pos3 + 1, pos4 - pos3 - 1);
            ejemplo = (provisional != "") ? provisional : "-";
        provisional = linea.substr(pos4 + 1, pos5 - pos4 - 1);
            cantW = (provisional != "") ? stod(provisional) : 1;
            // cantW = 1;
        provisional = linea.substr(pos5 + 1, pos6 - pos5 - 1); 
            cantT = (provisional != "") ? stod(provisional) : 1;
            // cantT = 1;
        provisional = linea.substr(pos6 + 1, pos7 - pos6 - 1); 
            mmr = (provisional != "") ? stod(provisional) : 0;
            // mmr = 0;
        provisional = linea.substr(pos7 + 1, pos8 - pos7 - 1); 
            resulT = (provisional != "") ? stod(provisional) : 0;
        provisional = linea.substr(pos8 + 1, pos9 - pos8 - 1); 
            lastW = (provisional != "") ? (provisional) : "10a";
            // lastW = "10a";
        
        string fechaWS = linea.substr(pos9 + 1);
        if (fechaWS.length() > 0) {
            fechaW.year = stoi(fechaWS.substr(0, 4));
            fechaW.month = stoi(fechaWS.substr(4, 2));
            fechaW.day = stoi(fechaWS.substr(6, 4));
        }
        else {
            Date var = getCurrentDate();
            fechaW.year = var.year;
            fechaW.month = var.month;
            fechaW.day = var.day;
        }

        if (hiragana.find_first_of("0123456789") != string::npos) {
            // cout << ":" << leccion << ":" << endl;
            hiragana = quitarBOM(hiragana);
            leccion = hiragana;
            // cout << ":" << kanji << ":" << endl;
            // for (int i = 0; i < leccion.length(); i++) {
                // cout << i << ": " << leccion[i] << " (" << int(leccion[i]) << ")" << endl;
            // }
            continue;
        }
        
        SeccionesJisho xd;
        xd.kanji = kanji;
        xd.hiragana = hiragana;
        xd.definicion = definicion;
        xd.ejemplo = ejemplo;
        xd.cantWins = cantW;
        xd.cantTotal = cantT;
        xd.lastWin = lastW;
        xd.MMR = mmr;
        xd.result = resulT;
        counter++;
        xd.date = fechaW;
        jisho.insert({{{nombreLeccion, leccion}, counter}, xd});
    }

    // Cerrar archivo
    archivo.close();
    
    if (archivo.is_open()) {
        cout << "ERROR: No se pudo cerrar el archivo!!" << endl;
        return;
    }
}

void updateMMR (bool ans, int i, vector<estudio> test) {

    double WINS = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins;
    double TOTAL = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal;
    double MMR = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].MMR;
    double WR =  WINS / TOTAL;
    Date varD = getCurrentDate();

    double LASTWIN;

    if (jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.year == 2026 &&
        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.month == 5 &&
        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.day == 5) 
        {
            // cout << "--- DEBUG --- REESTABLECIENDO FECHA..." << endl;
            LASTWIN = 0;
            jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date = varD;
        }
    if (jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0] == '1') {
        int YEAR = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.year * 365;
        int MONTH = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.month * 30;
        int DAY = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.day;

        LASTWIN = (varD.year * 365 + varD.month * 30 + varD.day) - (YEAR + MONTH + DAY);
    }
    else LASTWIN = 0;

    // cout << "--- DEBUG --- PRE:" << endl;
    // cout << "    WINS:" << WINS << endl;
    // cout << "    TOTAL:" << TOTAL << endl;
    // cout << "    WR:" << WR << endl;
    // cout << "    LW:" << LASTWIN << endl;
    // cout << "    MMR:" << MMR << endl;

    // cout << "--- DEBUG --- LASTWIN: " << LASTWIN << endl;

    if (ans) {
        WINS++;
        TOTAL++;
        
        if (jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0] == '0') {
            jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date = varD;
        }
        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[1] = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0];
        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0] = '1';

        if (WR >= 0.5) MMR += exp(2*log10(LASTWIN)) + 1;
        else MMR += exp(log10(LASTWIN)) + 1;

        // cout << "--- DEBUG --- PREPOST WIN:" << endl;
        // cout << "    WINS:" << WINS << endl;
        // cout << "    TOTAL:" << TOTAL << endl;
        // cout << "    WR:" << WR << endl;
        // cout << "    MMR:" << MMR << endl;
    }
    else {
        TOTAL++;
        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[1] = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0];
        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0] = '0';

        if (WR >= 0.5) MMR -= exp((1-WR)+1/(LASTWIN+1));
        else MMR -= exp((5-(5*WR))/(LASTWIN+1));

        // cout << "--- DEBUG --- PREPOST LOSS:" << endl;
        // cout << "    WINS:" << WINS << endl;
        // cout << "    TOTAL:" << TOTAL << endl;
        // cout << "    WR:" << WR << endl;
        // cout << "    MMR:" << MMR << endl;
    }

    WR = WINS / TOTAL;
    double RESULT;
    if (WR >= 0.5) RESULT = MMR + (MMR * (WINS / TOTAL)) + ((MMR * log10(LASTWIN + 1)) / 10);
    else RESULT = MMR - (MMR / (WINS / TOTAL + 1)) + ((MMR * log10(LASTWIN + 1)) / 10);

    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins = WINS;
    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal = TOTAL;
    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].MMR = MMR;
    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].result = RESULT;

    // cout << "--- DEBUG --- PREFINAL:" << endl;
    // cout << "    WINS:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins << endl;
    // cout << "    TOTAL:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal << endl;
    cout << "\n    WR:" << WR << endl;
    // cout << "    LW:" << LASTWIN << endl;
    cout << "    MMR:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].MMR;
    /*
        #include <iostream>
        #include <vector>
        #include <cmath>
        using namespace std;

        int main() {

            bool op;
            double WINS = 0;
            double TOTAL = 0;
            double MMR = 0;
            double LASTWIN = 0;
            double WR = 0;

            while (true) {
                cout << "XD" << endl;
                cin >> op;

                if (op) {
                    WINS++;
                    TOTAL++;
                    LASTWIN++;
                    if (WR >= 0.5) MMR += exp(2*log10(LASTWIN)) + 1;
                    else MMR += exp(log10(LASTWIN)) + 1;
                }
                else {
                    TOTAL++;
                    if (WR >= 0.5) MMR -= exp((1-WR)+1/(LASTWIN+1));
                    else MMR -= exp((5-(5*WR))/(LASTWIN+1));
                    LASTWIN = 0;
                }

                WR = WINS / TOTAL;
                double result;
                if (WR >= 0.5) result = MMR + (MMR * (WINS / TOTAL)) + ((MMR * log10(LASTWIN + 1)) / 10);
                else result = MMR - (MMR / (WINS / TOTAL + 1)) + ((MMR * log10(LASTWIN + 1)) / 10);

                cout << "\nMMR: " << MMR << endl;
                cout << "WINS: " << WINS << endl;
                cout << "TOTAL: " << TOTAL << endl;
                cout << "WR: " << WR << endl;
                cout << "LW: " << LASTWIN << endl;
                cout << "RESULT... " << result << endl;
                cout << endl;
            }

            return 0;
        }
        */
}

void corregirMMR (bool ans, int i, vector<estudio> test) {

    double WINS;
    double TOTAL;
    double MMR = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].MMR;
    double WR;
    Date varD = getCurrentDate();
    
    double LASTWIN;

    // cout << "--- DEBUG --- POST PRE CORRECTION:" << endl;
    // cout << "    WINS:" << WINS << endl;
    // cout << "    TOTAL:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal << endl;
    // cout << "    WR:" << WR << endl;
    // cout << "    MMR:" << MMR << endl;

    if (jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[1] == '1') {
        int YEAR = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.year * 365;
        int MONTH = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.month * 30;
        int DAY = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date.day;

        LASTWIN = (varD.year * 365 + varD.month * 30 + varD.day) - (YEAR + MONTH + DAY);
    }
    else LASTWIN = 0;

    if (ans) {
        WINS = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins + 1;
        TOTAL = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal;
        WR =  (WINS - 1) / (TOTAL - 1);
        
        if (jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[1] == '0') {
            jisho[{{test[i].LG, test[i].LM}, test[i].LC}].date = varD;
        }
        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0] = '1';

        //UNDO
        if (WR >= 0.5) MMR += exp((1-WR)+1/(LASTWIN+1));
        else MMR += exp((5-(5*WR))/(LASTWIN+1));

        // cout << "--- DEBUG --- PRE WIN CORRECTION:" << endl;
        // cout << "    WINS:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins + 1 - 1 << endl;
        // cout << "    TOTAL:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal - 1 << endl;
        // cout << "    WR:" << WR << endl;
        // cout << "    LW:" << LASTWIN << endl;
        // cout << "    MMR:" << MMR << endl;

        //CORRECT
        if (WR >= 0.5) MMR += exp(2*log10(LASTWIN)) + 1;
        else MMR += exp(log10(LASTWIN)) + 1;

        // cout << "--- DEBUG --- POST WIN CORRECTION:" << endl;
        // cout << "    WINS:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins + 1 - 1 << endl;
        // cout << "    TOTAL:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal - 1 << endl;
        cout << "    WR:" << WINS / TOTAL << endl;
        // cout << "    LW:" << LASTWIN << endl;
        cout << "    MMR:" << MMR << endl;
        cout << endl;
    }
    else {
        WINS = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins - 1;
        TOTAL = jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal;
        WR =  WINS / (TOTAL - 1);

        jisho[{{test[i].LG, test[i].LM}, test[i].LC}].lastWin[0] = '0';

        //UNDO
        if (WR >= 0.5) MMR -= exp(2*log10(LASTWIN)) + 1;
        else MMR -= exp(log10(LASTWIN)) + 1;

        // cout << "--- DEBUG --- PRE LOSS CORRECTION:" << endl;
        // cout << "    WINS:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins - 1<< endl;
        // cout << "    TOTAL:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal - 1 << endl;
        // cout << "    WR:" << WINS / TOTAL << endl;
        // cout << "    LW:" << LASTWIN << endl;
        // cout << "    MMR:" << MMR << endl;

        //CORRECT
        if (WR >= 0.5) MMR -= exp((1-WR)+1/(LASTWIN+1));
        else MMR -= exp((5-(5*WR))/(LASTWIN+1));

        // cout << "--- DEBUG --- POST LOSS CORRECTION:" << endl;
        // cout << "    WINS:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins - 1<< endl;
        // cout << "    TOTAL:" << jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal - 1 << endl;
        cout << "    WR:" << WINS / TOTAL << endl;
        // cout << "    LW:" << LASTWIN << endl;
        cout << "    MMR:" << MMR << endl;
        cout << endl;
    }

    WR = WINS / TOTAL;
    double RESULT;
    if (WR >= 0.5) RESULT = MMR + (MMR * (WINS / TOTAL)) + ((MMR * log10(LASTWIN + 1)) / 10);
    else RESULT = MMR - (MMR / (WINS / TOTAL + 1)) + ((MMR * log10(LASTWIN + 1)) / 10);

    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantWins = WINS;
    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].cantTotal = TOTAL;
    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].MMR = MMR;
    jisho[{{test[i].LG, test[i].LM}, test[i].LC}].result = RESULT;

    /*
        #include <iostream>
        #include <vector>
        #include <cmath>
        using namespace std;

        int main() {

            bool op;
            double WINS = 0;
            double TOTAL = 0;
            double MMR = 0;
            double LASTWIN = 0;
            double WR = 0;

            while (true) {
                cout << "XD" << endl;
                cin >> op;

                if (op) {
                    WINS++;
                    TOTAL++;
                    LASTWIN++;
                    if (WR >= 0.5) MMR += exp(2*log10(LASTWIN)) + 1;
                    else MMR += exp(log10(LASTWIN)) + 1;
                }
                else {
                    TOTAL++;
                    if (WR >= 0.5) MMR -= exp((1-WR)+1/(LASTWIN+1));
                    else MMR -= exp((5-(5*WR))/(LASTWIN+1));
                    LASTWIN = 0;
                }

                WR = WINS / TOTAL;
                double result;
                if (WR >= 0.5) result = MMR + (MMR * (WINS / TOTAL)) + ((MMR * log10(LASTWIN + 1)) / 10);
                else result = MMR - (MMR / (WINS / TOTAL + 1)) + ((MMR * log10(LASTWIN + 1)) / 10);

                cout << "\nMMR: " << MMR << endl;
                cout << "WINS: " << WINS << endl;
                cout << "TOTAL: " << TOTAL << endl;
                cout << "WR: " << WR << endl;
                cout << "LW: " << LASTWIN << endl;
                cout << "RESULT... " << result << endl;
                cout << endl;
            }

            return 0;
        }
        */
}

void updatearArchivos (string nombreArchivo, string nombreLeccion) {

    ofstream archivo;
    archivo.open(nombreArchivo);

    if (!archivo.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo!!" << endl;
        return;
    }

    archivo << "\xEF\xBB\xBF";
    archivo << "Hiragana,Kanji,Definicion,Ejemplo,CantW,CantT,MMR,Result,LastW,DATE" << endl;

    string nombreLeccionPart = "xd";
    for (auto& elemento : jisho) {

        if (elemento.first.first.first != nombreLeccion) continue;
        if (nombreLeccionPart != elemento.first.first.second) {
            nombreLeccionPart = elemento.first.first.second;
            archivo << nombreLeccionPart << ",,,,,,,,," << endl;
        }

        string YEAR = to_string(elemento.second.date.year);
        string MONTH;
            if (elemento.second.date.month >= 10) MONTH = to_string(elemento.second.date.month);
            else MONTH = "0" + to_string(elemento.second.date.month);
        string DAY;
            if (elemento.second.date.day >= 10) DAY = to_string(elemento.second.date.day);
                else DAY = "0" + to_string(elemento.second.date.day);

        string fechaExport = YEAR + MONTH + DAY;

        archivo <<
                elemento.second.hiragana << "," << 
                elemento.second.kanji << "," << 
                elemento.second.definicion << "," << 
                elemento.second.ejemplo << "," << 
                elemento.second.cantWins << "," << 
                elemento.second.cantTotal << "," << 
                elemento.second.MMR << "," <<
                elemento.second.result << "," <<
                elemento.second.lastWin << "," <<
                fechaExport << endl;
    }

    // Cerrar archivo
    archivo.close();
    
    if (archivo.is_open()) {
        // cout << "ERROR: No se pudo cerrar el archivo!!" << endl;
        return;
    }
}

bool existeArchivo(string baseNombre) {

    ifstream archivo;
    archivo.open(baseNombre);

    if (!archivo.is_open()) {
        // cout << "--- DEBUG --- No existe el archivo!!" << endl;
        return 0;
    }
    else {
        // cout << "--- DEBUG --- Ya existe el archivo!!" << endl;
        return 1;
    }
}

string generarNombreUnico(const string& carpeta, const string& baseNombre) {
    string nombre = baseNombre + ".zip";
    int contadorNombre = 2;

    // cout << "--- DEBUG --- Intento de nombre actual del archivo: !!!" << nombre << "!!!" << endl;

    while (existeArchivo(nombre)) {
        nombre = baseNombre + "_" + to_string(contadorNombre) + ".zip";
        contadorNombre++;

        // cout << "--- DEBUG --- Nuevo nombre del archivo ya existe, modificado a: !!!" << nombre << "!!!" << endl;
        // cout << "Ruta: !!!" << nombre << "!!!" << endl;
    }

    // cout << "--- DEBUG --- Nuevo nombre del archivo: !!!" << nombre << "!!!" << endl;
    return nombre;
}

void guardarVersionArchivosACT () {
    Date nombreArchivoZIP = getCurrentDate();
    string nombreArchivoZIPSTR = to_string(nombreArchivoZIP.year) 
                                + to_string(nombreArchivoZIP.month) 
                                + to_string(nombreArchivoZIP.day);

    string carpeta = "\"C:\\Users\\whati\\Desktop\\VisualSC\\cpp\\PROPIO\\";
    nombreArchivoZIPSTR = generarNombreUnico(carpeta, nombreArchivoZIPSTR);

    string comandoPowerShell = "powershell Compress-Archive -Path "
                                + carpeta + "Kanjis300.csv\","
                                + carpeta + "Kanjis300SP.csv\"," 
                                + carpeta + "Kanjis700.csv\","
                                + carpeta + "KanjisRG.csv\" " 
                                "-DestinationPath "
                                + carpeta + nombreArchivoZIPSTR + "\""; 

    // cout << "--- DEBUG --- Comando final a ejecutar (powershell):\n" << comandoPowerShell << endl;

    // powershell Compress-Archive -Path 
    // "C:\Users\Ricardo\Documents\Proyecto\file1.csv",
    // "C:\Users\Ricardo\Documents\Proyecto\file2.csv"
    //  -DestinationPath "C:\Users\Ricardo\Documents\Proyecto\backup.zip"

    system(comandoPowerShell.c_str());
}

string coutPRE(vector<estudio> test, int i, vector<string> pre)  {

    string progreso = "(" + to_string(i + 1) + " / " + to_string(test.size()) + ") ";

    string pregunta = "";

    for (int T = 0; T < pre.size(); T++) {

        // cout << "--- DEBUG --- Valor de i: " << i << endl;
        // cout << "--- DEBUG --- Valor de pre.size(): " << pre.size() << endl;
        
        if (T != 0) pregunta += " : ";

        switch (preguntasMAPA[pre[T]]) {
            case 1: //kanji
                pregunta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].kanji;
                break;
            
            case 2: //hiragana
                pregunta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].hiragana;
                break;
            
            case 3: //definicion
                pregunta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].definicion;
                break;
            
            case 4: // ejemplo
                pregunta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].ejemplo;
                break;
        }
    }

    progreso += pregunta + "...";

    return progreso;
}

string coutRES(vector<estudio> test, int i, vector<string> res)  {

    string respuesta = "";
    // cout << "--- DEBUG --- cant de valores en res:" << res.size() << endl;
    for (int T = 0; T < res.size(); T++) {

        if (T != 0) respuesta += " : ";

        // cout << "--- DEBUG --- res[i]: " << res[i] << endl;
        // cout << "--- DEBUG --- preguntasMAPA[res[i]]: " << preguntasMAPA[res[i]] << endl;
        switch (preguntasMAPA[res[T]]) {
        case 1: //kanji
            // cout << "--- DEBUG --- CASO 1 (RES)" << endl;
            respuesta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].kanji;
            break;
        
        case 2: //hiragana
            // cout << "--- DEBUG --- CASO 2 (RES)" << endl;
            respuesta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].hiragana;
            break;
        
        case 3: //definicion
            // cout << "--- DEBUG --- CASO 3 (RES)" << endl;
            respuesta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].definicion;
            break;
        
        case 4: // ejemplo
            // cout << "--- DEBUG --- CASO 4 (RES)" << endl;
            respuesta += jisho[{{test[i].LG, test[i].LM}, test[i].LC}].ejemplo;
            break;
        }
    }

    return respuesta;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    leerArchivo("Kanjis300.csv", "L300");
    leerArchivo("Kanjis300SP.csv", "LSP");
    leerArchivo("Kanjis700.csv", "L700");
    leerArchivo("KanjisRG.csv", "LRG");

    string lesson = "xd";

    while (true) {
        string opcion = "";
        vector<string> lecciones, opcionesPRE, opcionesRES;

        // SE INGRESAN LAS PREGUNTAS
        cout << "Ingresa las preguntas... \n - Kanji\n - Yomikata\n - Definicion\n - Ejemplo\n - CONTINUAR - SAVE - UNRANKED - TERMINAR ...: " << endl;
        cin >> opcion;
        while (opcion != "CONTINUAR" && opcion != "TERMINAR" && opcion != "UNRANKED" && opcion != "SAVE") {

            opcionesPRE.push_back(opcion);
            cout << "\nPreguntas ingresadas... ";
            for (int i = 0; i < opcionesPRE.size(); i++) cout << opcionesPRE[i] << ", ";

            cout << "\n\nIngresa las preguntas... \n - Kanji\n - Yomikata\n - Definicion\n - Ejemplo\n - CONTINUAR - SAVE - UNRANKED - TERMINAR ...: " << endl;
            cin >> opcion;
        }

        if (opcion == "TERMINAR") break;
        if (opcion == "UNRANKED") {
            lesson = opcion;
            break;
        }
        if (opcion == "SAVE") {
            updatearArchivos("Kanjis300.csv", "L300");
            updatearArchivos("Kanjis300SP.csv", "LSP");
            updatearArchivos("Kanjis700.csv", "L700");
            updatearArchivos("KanjisRG.csv", "LRG");
            lesson = opcion;
            break;
        }

        // SE INGRESAN LAS RESPUESTAS
        cout << "\nIngresa las respuestas... \n - Kanji\n - Yomikata\n - Definicion\n - Ejemplo\n - CONTINUAR - SAVE - UNRANKED - TERMINAR ...: " << endl;
        cin >> opcion;
        while (opcion != "CONTINUAR" && opcion != "TERMINAR" && opcion != "UNRANKED" && opcion != "SAVE") {

            opcionesRES.push_back(opcion);
            cout << "\nRespuestas ingresadas... ";
            for (int i = 0; i < opcionesRES.size(); i++) cout << opcionesRES[i] << ", ";

            cout << "\n\nIngresa las respuestas... \n - Kanji\n - Yomikata\n - Definicion\n - Ejemplo\n - CONTINUAR - SAVE - UNRANKED - TERMINAR ...: " << endl;
            cin >> opcion;
        }

        if (opcion == "TERMINAR") break;
        if (opcion == "UNRANKED") {
            lesson = opcion;
            break;
        }
        if (opcion == "SAVE") {
            updatearArchivos("Kanjis300.csv", "L300");
            updatearArchivos("Kanjis300SP.csv", "LSP");
            updatearArchivos("Kanjis700.csv", "L700");
            updatearArchivos("KanjisRG.csv", "LRG");
            lesson = opcion;
            break;
        }

        // SE INGRESAN LAS LECCIONES
        cout << "\nIngresa la leccion... \n - L300L1 - L300L15\n - LSPL1 - LSPL6\n - L700L1 - L700L32\n - LRGL1 - LRGL40\n - CONTINUAR - SAVE - UNRANKED - TERMINAR ...: " << endl;
        cin >> lesson;
        while (lesson != "CONTINUAR" && lesson != "TERMINAR" && lesson != "UNRANKED") {

            lecciones.push_back(lesson);
            cout << "\nLecciones ingresadas... ";
            for (int i = 0; i < lecciones.size(); i++) cout << lecciones[i] << ", ";

            cout << "\n\nIngresa la leccion... \n - L300L1 - L300L15\n - LSPL1 - LSPL6\n - L700L1 - L700L32\n - LRGL1 - LRGL40\n - CONTINUAR - SAVE - UNRANKED - TERMINAR ...: " << endl;
            cin >> lesson;
        }

        if (lesson == "TERMINAR" || lesson == "UNRANKED") break;
        if (lesson == "SAVE") {
            updatearArchivos("Kanjis300.csv", "L300");
            updatearArchivos("Kanjis300SP.csv", "LSP");
            updatearArchivos("Kanjis700.csv", "L700");
            updatearArchivos("KanjisRG.csv", "LRG");
            break;
        }

        vector<estudio> test = buscarPorLeccion(lecciones);    

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // EMPIEZA EL EXAMEN
        bool terminar = 1;
        while (terminar == 1) {

            mt19937 g(chrono::steady_clock::now().time_since_epoch().count());
            shuffle(test.begin(), test.end(), g);

            int sennal = 0;

            terminar = 0;
            for (int i = 0; i < test.size(); i++) {
            int repESP = 0;

                do {
                    repESP = 0;
                    cout << coutPRE(test, i, opcionesPRE) << endl;
                    
                    if (recibirSennal() == 75) { 
                        repESP = 1;
                        int j = i-1;
                        while (j != i) {
                            cout << coutRES(test, j, opcionesRES) << " " << (test[j].acertado == 1 ? "O" : "X") << endl;
                            sennal = recibirSennal();
                            if (sennal == 75) j--;
                            else if (sennal == 77) j++;
                            else if (sennal == 13) {
                                test[j].acertado = 1;
                                cout << "CAMBIO REALIZADO... " << coutRES(test, j, opcionesRES) << " -> O" << endl;
                                corregirMMR(1, j, test);
                                break;
                            }
                            else if (sennal == 8) {
                                test[j].acertado = 0;
                                cout << "CAMBIO REALIZADO... " << coutRES(test, j, opcionesRES) << " -> X" << endl;
                                corregirMMR(0, j, test);
                                break;
                            }
                        }
                    } 
                } while (repESP == 1);

                cout << coutRES(test, i, opcionesRES);
                do {
                    sennal = recibirSennal();
                } while (sennal != 13 && sennal != 8);
                
                if (sennal == 13) {
                    cout << " : O";
                    updateMMR(1, i, test);
                    test[i].acertado = 1;
                }
                else if (sennal == 8) {
                    cout << " : X";
                    updateMMR(0, i, test);
                    terminar = 1;
                }

                cout << "\n" << endl;
            }

            vector<estudio> XD;
            for (int xd = 0; xd < test.size(); xd++) {
                if (test[xd].acertado == 0) XD.push_back(test[xd]);
            }

            test = XD;

            if (terminar == 1) cout << "\n--- VUELTA TERMINADA --- " << endl;
            else cout << "\n--- LECCION COMPLETADA --- " << endl;
            cout << endl;
        }
    }   

    if (lesson == "UNRANKED" || lesson == "SAVE") return 0;

    guardarVersionArchivosACT();

    updatearArchivos("Kanjis300.csv", "L300");
    updatearArchivos("Kanjis300SP.csv", "LSP");
    updatearArchivos("Kanjis700.csv", "L700");
    updatearArchivos("KanjisRG.csv", "LRG");
    
    return 0;
}

// EXPERIMENTO INICIO


    // int rep = (kanji.size() / 3);
    // for (int i = 0; i < rep - 1; i++) {

    //     string kanjisub = kanji.substr(0, 3);
    //     kanji = kanji.substr(3, kanji.length());
    //     cout << kanjisub << endl;
    // }

    // cout << kanji;
    // EXPERIMENTO FIN