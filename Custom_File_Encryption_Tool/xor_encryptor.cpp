// Binde die iostream-Bibliothek ein, damit wir Texte in der Konsole ausgeben können (Dołącz bibliotekę iostream, aby móc wypisywać tekst w konsoli)
#include <iostream>
// Binde die fstream-Bibliothek ein, um Dateien zu lesen und zu schreiben (Dołącz bibliotekę fstream, aby czytać i zapisywać pliki)
#include <fstream>
// Binde die vector-Bibliothek ein, damit wir eine dynamische Liste von Bytes nutzen können (Dołącz bibliotekę vector, aby móc używać dynamicznej listy bajtów)
#include <vector>
// Binde die string-Bibliothek ein, um Texte wie Dateinamen oder Passwörter zu speichern (Dołącz bibliotekę string, aby przechowywać teksty takie jak nazwy plików czy hasła)
#include <string>

bool processFile(const std::string& inputPath, const std::string& outputPath, const std::string& key) {
    std::ifstream inputFile(inputPath, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Fehler: Konnte Eingabedatei nicht oeffnen: " << inputPath << "\n";
        return false;
    }

    inputFile.seekg(0, std::ios::end);
    std::streamsize fileSize = inputFile.tellg();
    inputFile.seekg(0, std::ios::beg);

    if (fileSize < 0) {
        std::cerr << "Fehler: Ungueltige Dateigroesse.\n";
        return false;
    }
}

// Definiere eine Funktion, die eine Datei verschlüsselt oder entschlüsselt (Zdefiniuj funkcję, która szyfruje lub deszyfruje plik)
void encryptDecryptFile(const std::string& inputFilePath, const std::string& outputFilePath, const std::string& key) {
    // Gib auf dem Bildschirm aus, welche Datei gerade bearbeitet wird (Wypisz na ekranie, który plik jest aktualnie przetwarzany)
    std::cout << "Processing file: " << inputFilePath << "...\n";

    // Öffne die Eingabedatei im Binärmodus (std::ios::binary) zum Lesen (std::ifstream) (Otwórz plik wejściowy w trybie binarnym do odczytu)
    std::ifstream inputFile(inputFilePath, std::ios::binary);

    // Prüfe, ob die Datei wirklich geöffnet werden konnte, z. B. weil sie existiert (Sprawdź, czy plik udało się faktycznie otworzyć, np. ponieważ istnieje)
    if (!inputFile.is_open()) {
        // Gib eine Fehlermeldung aus, falls die Datei nicht geöffnet werden konnte (Wypisz komunikat o błędzie, jeśli nie udało się otworzyć pliku)
        std::cerr << "Error: Could not open file " << inputFilePath << "!\n";
        // Beende die Funktion sofort, weil wir ohne Eingabedatei nicht weitermachen können (Zakończ funkcję od razu, bo bez pliku wejściowego nie możemy iść dalej)
        return;
    }

    // Springe ans Ende der Datei, um ihre Größe in Bytes herauszufinden (Przeskocz na koniec pliku, aby sprawdzić jego rozmiar w bajtach)
    inputFile.seekg(0, std::ios::end);
    // Speichere die Position am Ende der Datei als Gesamtgröße in Bytes (Zapisz pozycję na końcu pliku jako całkowity rozmiar w bajtach)
    std::streamsize fileSize = inputFile.tellg();
    // Springe wieder zurück an den Anfang der Datei (Byte Nummer 0), damit wir alles von vorne lesen können (Wróć z powrotem na początek pliku, aby przeczytać całość od nowa)
    inputFile.seekg(0, std::ios::beg);

    // Erstelle einen Vektor aus unsigned char mit genau so vielen Plätzen, wie die Datei Bytes hat (Stwórz wektor typu unsigned char o dokładnie takiej liczbie miejsc, ile bajtów ma plik)
    std::vector<unsigned char> fileBytes(static_cast<size_t>(fileSize));

    // Prüfe, ob die Datei nicht leer ist (Sprawdź, czy plik nie jest pusty)
    if (fileSize > 0) {
        // Lese alle Bytes der Datei auf einmal in unseren Vektor ein (Wczytaj wszystkie bajty z pliku naraz do naszego wektora)
        inputFile.read(reinterpret_cast<char*>(fileBytes.data()), fileSize);
    }

    // Schließe die Eingabedatei ordentlich, um Systemressourcen freizugeben (Zamknij porządnie plik wejściowy, aby zwolnić zasoby systemu)
    inputFile.close();

    // Hole die Länge des geheimen Schlüssels als vorzeichenlose Zahl (size_t) (Pobierz długość tajnego klucza jako liczbę bez znaku)
    size_t keyLength = key.length();

    // Prüfe, ob der Schlüssel nicht leer ist, damit wir nicht durch 0 teilen (Sprawdź, czy klucz nie jest pusty, aby nie dzielić przez 0)
    if (keyLength == 0) {
        // Gib einen Fehler aus, wenn kein Schlüssel angegeben wurde (Wypisz błąd, jeśli nie podano klucza)
        std::cerr << "Error: Key cannot be empty!\n";
        // Beende die Funktion vorzeitig (Zakończ funkcję przedwcześnie)
        return;
    }

    // Gehe mit einer Schleife durch jedes einzelne Byte im Vektor (Przejdź pętlą przez każdy pojedynczy bajt w wektorze)
    for (size_t i = 0; i < fileBytes.size(); ++i) {
        // Wähle das passende Zeichen aus dem Schlüssel (mit Modulo % wiederholt es sich von vorne) (Wybierz odpowiedni znak z klucza - dzięki modulo % powtarza się od początku)
        unsigned char keyByte = static_cast<unsigned char>(key[i % keyLength]);
        // Verknüpfe das aktuelle Datei-Byte mit dem Schlüssel-Byte per XOR (^) und überschreibe das Byte (Połącz aktualny bajt pliku z bajtem klucza przez XOR i nadpisz bajt)
        fileBytes[i] = fileBytes[i] ^ keyByte;
    }

    // Öffne die Ausgabedatei im Binärmodus zum Schreiben (std::ofstream) (Otwórz plik wyjściowy w trybie binarnym do zapisu)
    std::ofstream outputFile(outputFilePath, std::ios::binary);

    // Prüfe, ob die Ausgabedatei geöffnet werden konnte (Sprawdź, czy plik wyjściowy udało się otworzyć)
    if (!outputFile.is_open()) {
        // Gib eine Fehlermeldung aus, wenn das Schreiben nicht möglich ist (Wypisz błąd, jeśli nie można zapisać pliku)
        std::cerr << "Error: Could not create output file " << outputFilePath << "!\n";
        // Beende die Funktion vorzeitig (Zakończ funkcję przedwcześnie)
        return;
    }

    // Prüfe, ob es Bytes zum Schreiben gibt (Sprawdź, czy są bajty do zapisania)
    if (!fileBytes.empty()) {
        // Schreibe alle veränderten Bytes in die neue Datei (Zapisz wszystkie zmienione bajty do nowego pliku)
        outputFile.write(reinterpret_cast<const char*>(fileBytes.data()), static_cast<std::streamsize>(fileBytes.size()));
    }

    // Schließe die Ausgabedatei ordentlich (Zamknij porządnie plik wyjściowy)
    outputFile.close();

    // Gib eine Erfolgsmeldung mit dem Namen der Ausgabedatei aus (Wypisz komunikat o sukcesie z nazwą pliku wyjściowego)
    std::cout << "Success! Output saved to: " << outputFilePath << "\n\n";
}

// Die Hauptfunktion main(), mit der jedes C++-Programm startet (Główna funkcja main(), od której zaczyna się każdy program w C++)
int main() {
    // Lege den Namen für unsere Testdatei fest (Ustal nazwę dla naszego pliku testowego)
    std::string testFilename = "secret_message.txt";
    // Lege den geheimen Schlüssel für das XOR-Verfahren fest (Ustal tajny klucz do szyfrowania XOR)
    std::string secretKey = "SuperSecretKey123";
    // Lege den Namen für die verschlüsselte Datei fest (Ustal nazwę dla zaszyfrowanego pliku)
    std::string encryptedFilename = "encrypted_file.enc";
    // Lege den Namen für die wieder entschlüsselte Datei fest (Ustal nazwę dla ponownie odszyfrowanego pliku)
    std::string decryptedFilename = "decrypted_message.txt";

    // Öffne eine Datei zum Schreiben von normalem Text (Otwórz plik do zapisu zwykłego tekstu)
    std::ofstream sampleFile(testFilename);
    // Schreibe die Testnachricht in die Datei (Wpisz wiadomość testową do pliku)
    sampleFile << "Top Secret Portfolio Project: Python and C++ rule!";
    // Schließe die Testdatei (Zamknij plik testowy)
    sampleFile.close();

    // Schritt 1: Verschlüssele die Testdatei in eine neue Datei (Krok 1: Zaszyfruj plik testowy do nowego pliku)
    encryptDecryptFile(testFilename, encryptedFilename, secretKey);

    // Schritt 2: Entschlüssele die verschlüsselte Datei zurück in Klartext (Krok 2: Odszyfruj zaszyfrowany plik z powrotem do czytelnego tekstu)
    encryptDecryptFile(encryptedFilename, decryptedFilename, secretKey);

    // Gib 0 zurück, um dem Betriebssystem zu signalisieren, dass alles fehlerfrei lief (Zwróć 0, aby zasygnalizować systemowi operacyjnemu, że wszystko poszło bez błędu)
    return 0;
}
