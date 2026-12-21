// Binde iostream ein, um Ausgaben wie Statusmeldungen in der Konsole anzuzeigen (Dołącz iostream, aby wypisywać komunikaty statusu w konsoli)
#include <iostream>
// Binde fstream ein, um Dateien binär zu lesen und zu schreiben (Dołącz fstream, aby czytać i zapisywać pliki binarnie)
#include <fstream>
// Binde vector ein, um die Rohdaten (Bytes) der Datei dynamisch zu speichern (Dołącz vector, aby dynamicznie przechowywać surowe dane - bajty - pliku)
#include <vector>
// Binde string ein, um Pfade, Modi und Schlüssel komfortabel zu verarbeiten (Dołącz string, aby wygodnie obsługiwać ścieżki, tryby i klucze)
#include <string>

// Funktion, die eine Datei per XOR-Verfahren verschlüsselt oder entschlüsselt (Funkcja, która szyfruje lub deszyfruje plik metodą XOR)
bool processFile(const std::string& inputPath, const std::string& outputPath, const std::string& key) {
    // Öffne die Eingabedatei im Binärmodus (Otwórz plik wejściowy w trybie binarnym)
    std::ifstream inputFile(inputPath, std::ios::binary);
    // Prüfe, ob das Öffnen fehlgeschlagen ist (Sprawdź, czy otwarcie pliku się nie udało)
    if (!inputFile.is_open()) {
        // Schreibe die Fehlermeldung auf den Fehlerkanal std::cerr (Wypisz komunikat o błędzie na kanał błędów std::cerr)
        std::cerr << "Fehler: Konnte Eingabedatei nicht oeffnen: " << inputPath << "\n";
        // Gib false zurück, um einen Misserfolg zu melden (Zwróć false, aby zgłosić niepowodzenie)
        return false;
    }

    // Springe ans Ende der Datei, um ihre Größe zu messen (Przeskocz na koniec pliku, aby zmierzyć jego rozmiar)
    inputFile.seekg(0, std::ios::end);
    // Speichere die Dateigröße in Bytes (Zapisz rozmiar pliku w bajtach)
    std::streamsize fileSize = inputFile.tellg();
    // Springe zurück an den Anfang der Datei (Wróć na początek pliku)
    inputFile.seekg(0, std::ios::beg);

    // Prüfe auf negative Dateigröße als Sicherheitsnetz (Sprawdź ujemny rozmiar pliku jako zabezpieczenie)
    if (fileSize < 0) {
        // Melde den Lesefehler (Zgłoś błąd odczytu)
        std::cerr << "Fehler: Ungueltige Dateigroesse.\n";
        // Beende mit false (Zakończ z wynikiem false)
        return false;
    }

    // Erstelle einen Vektor mit Platz für alle Bytes der Datei (Utwórz wektor z miejscem na wszystkie bajty pliku)
    std::vector<unsigned char> buffer(static_cast<size_t>(fileSize));

    // Lese nur dann, wenn die Datei nicht leer ist (Czytaj tylko wtedy, gdy plik nie jest pusty)
    if (fileSize > 0) {
        // Kopiere alle Bytes in den Vektor (Skopiuj wszystkie bajty do wektora)
        inputFile.read(reinterpret_cast<char*>(buffer.data()), fileSize);
        // Prüfe, ob beim Lesen ein Fehler auftrat (Sprawdź, czy podczas odczytu wystąpił błąd)
        if (!inputFile) {
            // Gib eine Fehlermeldung aus (Wypisz komunikat o błędzie)
            std::cerr << "Fehler: Beim Lesen der Datei ist ein Problem aufgetreten.\n";
            // Beende mit false (Zakończ z wynikiem false)
            return false;
        }
    }

    // Schließe die Eingabedatei (Zamknij plik wejściowy)
    inputFile.close();

    // Speichere die Länge des Schlüssels (Zapisz długość klucza)
    const size_t keyLength = key.size();
    // Verhindere eine Division durch Null bei leerem Schlüssel (Zapobiegnij dzieleniu przez zero przy pustym kluczu)
    if (keyLength == 0) {
        // Informiere den Nutzer über den fehlenden Schlüssel (Poinformuj użytkownika o braku klucza)
        std::cerr << "Fehler: Der Schluessel darf nicht leer sein.\n";
        // Beende mit false (Zwróć false)
        return false;
    }

    // Verarbeite jedes Byte mit dem XOR-Operator (Przetwórz każdy bajt operatorem XOR)
    for (size_t i = 0; i < buffer.size(); ++i) {
        // Hole das passende Schlüsselbyte zyklisch mit Modulo % (Pobierz odpowiedni bajt klucza cyklicznie za pomocą modulo %)
        const unsigned char keyByte = static_cast<unsigned char>(key[i % keyLength]);
        // Wende XOR an (Zastosuj operację XOR)
        buffer[i] ^= keyByte;
    }

    // Öffne die Ausgabedatei im Binärmodus (Otwórz plik wyjściowy w trybie binarnym)
    std::ofstream outputFile(outputPath, std::ios::binary);
    // Prüfe, ob die Ausgabedatei erstellt werden konnte (Sprawdź, czy udało się utworzyć plik wyjściowy)
    if (!outputFile.is_open()) {
        // Gib einen Fehler aus (Wypisz błąd)
        std::cerr << "Fehler: Konnte Ausgabedatei nicht erstellen: " << outputPath << "\n";
        // Beende mit false (Zwróć false)
        return false;
    }

    // Schreibe den Puffer nur, wenn er Daten enthält (Zapisz bufor tylko wtedy, gdy zawiera dane)
    if (!buffer.empty()) {
        // Schreibe alle Bytes in die Zieldatei (Zapisz wszystkie bajty do pliku docelowego)
        outputFile.write(reinterpret_cast<const char*>(buffer.data()), static_cast<std::streamsize>(buffer.size()));
        // Prüfe, ob beim Schreiben ein Fehler auftrat (Sprawdź, czy podczas zapisu wystąpił błąd)
        if (!outputFile) {
            // Gib einen Fehler aus (Wypisz błąd)
            std::cerr << "Fehler: Beim Schreiben der Ausgabedatei ist ein Problem aufgetreten.\n";
            // Beende mit false (Zwróć false)
            return false;
        }
    }

    // Schließe die Ausgabedatei (Zamknij plik wyjściowy)
    outputFile.close();
    // Signalisiere Erfolg (Zasygnalizuj sukces)
    return true;
}

// Zeige eine kurze Hilfe an, wenn Argumente fehlen (Wyświetl krótką pomoc, gdy brakuje argumentów)
void printUsage() {
    // Erkläre die erwartete Syntax (Wyjaśnij oczekiwaną składnię)
    std::cout << "Verwendung:\n"
              << "  xor_encryptor <encrypt|decrypt> <eingabe> <ausgabe> <schluessel>\n";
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
