#include <iostream>
#include <conio.h> 

using namespace std;

enum Ixtisas {
    CERRAH = 1,
    KARDIOLOQ,
    TERAPEVT,
    STOMATOLOQ,
    DIGER
};

const char* getIxtisasAdi(Ixtisas ixtisas) {
    switch (ixtisas) {
        case CERRAH: 
            return "Cerrah";
        case KARDIOLOQ: 
            return "Kardioloq";
        case TERAPEVT: 
            return "Terapevt";
        case STOMATOLOQ: 
            return "Stomatoloq";
        default: 
            return "Diger";
    }
}

struct Doctor {
    int id;
    char Ad[50];
    char Soyad[50];
    Ixtisas ixtisas;
    int Tecrubesi;
    char Nomresi[20];
    char Maili[50];
};

void printDoctor(Doctor* doc) {
    if (doc == nullptr) 
        return;
    cout << "\n-----------------------------\n";
    cout << "ID: " << doc->id << "\n"
         << "Ad/Soyad: " << doc->Ad << " " << doc->Soyad << "\n"
         << "Ixtisas: " << getIxtisasAdi(doc->ixtisas) << "\n"
         << "Tecrubesi: " << doc->Tecrubesi << " il\n"
         << "Nomresi: " << doc->Nomresi << "\n"
         << "Maili: " << doc->Maili << "\n";
    cout << "-----------------------------\n";
}

void addDoctor(Doctor* doctors[], int& doctorCount, int maxDoctors) {
    if (doctorCount >= maxDoctors) {
        cout << "Sistem doludur! Daha cox hekim elave edile bilmez.\n";
        return;
    }

    Doctor* newDoc = new Doctor(); 

    cout << "\n--- Yeni Hekim Elave Et ---\n";
    cout << "ID daxil edin: "; 
    cin >> newDoc->id;
    cout << "Ad: "; 
    cin >> newDoc->Ad;
    cout << "Soyad: "; 
    cin >> newDoc->Soyad;
    
    int ixtisasSecimi;
    cout << "Ixtisas (1-Cerrah, 2-Kardioloq, 3-Terapevt, 4-Stomatoloq, 5-Diger): ";
    cin >> ixtisasSecimi;
    newDoc->ixtisas = static_cast<Ixtisas>(ixtisasSecimi);

    cout << "Tecrubesi (il olaraq): "; 
    cin >> newDoc->Tecrubesi;
    cout << "Nomresi: "; 
    cin >> newDoc->Nomresi;
    cout << "Maili: "; 
    cin >> newDoc->Maili;

    doctors[doctorCount] = newDoc;
    doctorCount++;
    cout << "Hekim ugurla elave edildi!\n";
}

void updateDoctor(Doctor* doctors[], int doctorCount) {
    if (doctorCount == 0) 
    { 
        cout << "Sistemde hekim yoxdur.\n"; 
        return; 
    }
    
    int searchId;
    cout << "Yenilemek istediyiniz hekimin ID-sini daxil edin: ";
    cin >> searchId;

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i]->id == searchId) {
            cout << "Yeni nomreni daxil edin (Hazirki: " << doctors[i]->Nomresi << "): ";
            cin >> doctors[i]->Nomresi;
            cout << "Yeni maili daxil edin (Hazirki: " << doctors[i]->Maili << "): ";
            cin >> doctors[i]->Maili;
            cout << "Yeni tecrube ilini daxil edin (Hazirki: " << doctors[i]->Tecrubesi << "): ";
            cin >> doctors[i]->Tecrubesi;
            cout << "Melumatlar yenilendi!\n";
            return;
        }
    }
    cout << "Bu ID ile hekim tapilmadi.\n";
}

void getDoctors(Doctor* doctors[], int doctorCount) {
    if (doctorCount == 0) {
         cout << "Sistemde hekim yoxdur.\n";
         return;
    }

    int secim;
    cout << "1. Butun hekimleri goster\n2. Tecrubeye gore filterle (Minimum il)\nSeçiminiz: ";
    cin >> secim;

    if (secim == 1) {
        for (int i = 0; i < doctorCount; i++) {
            printDoctor(doctors[i]);
        }
    } 
    else if (secim == 2) {
        int minTecrube;
        cout << "Minimum nece il tecrubesi olanlar gosterilsin? : ";
        cin >> minTecrube;
        
        bool tapildi = false;
        for (int i = 0; i < doctorCount; i++) {
            if (doctors[i]->Tecrubesi >= minTecrube) {
                printDoctor(doctors[i]);
                tapildi = true;
            }
        }
        if (!tapildi) 
            cout << "Bu tecrubeye uygun hekim tapilmadi.\n";
    }
}

void getDoctorById(Doctor* doctors[], int doctorCount) {
    if (doctorCount == 0) 
    { 
        cout << "Sistemde hekim yoxdur.\n"; 
        return; 
    }
    
    int searchId;
    cout << "Axtarmaq istediyiniz ID-ni daxil edin: ";
    cin >> searchId;

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i]->id == searchId) {
            printDoctor(doctors[i]);
            return;
        }
    }
    cout << "Bu ID ile hekim tapilmadi.\n";
}

void displayMenu(int selectedIndex) {
    system("cls"); 
    const char* options[] = {
        "Add Doctor",
        "UPDATE Doctor",
        "Get Doctors",
        "Get Doctor By Id",
        "EXIT"
    };

    for (int i = 0; i < 5; i++) {
        if (i == selectedIndex) {
            cout << "  >> [ " << options[i] << " ] << \n"; 
        } 
        else {
            cout << "     " << options[i] << "\n";
        }
    }
}

int main() {
    const int MAX_DOCTORS = 100;
    Doctor* doctors[MAX_DOCTORS]; 
    int doctorCount = 0;          
    
    int selectedIndex = 0;
    const int totalOptions = 5;
    bool isRunning = true;

    while (isRunning) {
        displayMenu(selectedIndex);

        int key = _getch(); 

        if (key == 224) { 
            key = _getch(); 
            
            if (key == 72) { 
                selectedIndex--;
                if (selectedIndex < 0) 
                    selectedIndex = totalOptions - 1; 
            } 
            else if (key == 80) { 
                selectedIndex++;
                if (selectedIndex >= totalOptions) 
                    selectedIndex = 0; 
            }
        } 
        else if (key == 13) { 
            system("cls"); 
            
            switch (selectedIndex) {
                case 0: 
                    addDoctor(doctors, doctorCount, MAX_DOCTORS); 
                    break;
                case 1: 
                    updateDoctor(doctors, doctorCount); 
                    break;
                case 2: 
                    getDoctors(doctors, doctorCount); 
                    break;
                case 3: 
                    getDoctorById(doctors, doctorCount); 
                    break;
                case 4: 
                    for (int i = 0; i < doctorCount; i++) {
                        delete doctors[i]; 
                    }
                    cout << "Proqramdan cixilir...\n";
                    isRunning = false;
                    break;
            }
            
            if (isRunning) {
                cout << "\nMenyuya qayitmaq ucun her hansi bir duymeni basin...";
                _getch(); 
            }
        }
    }
    return 0;
}