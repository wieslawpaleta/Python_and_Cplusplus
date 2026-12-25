// Binde iostream ein, damit wir Ausgaben und Fehlermeldungen in der Konsole anzeigen können (Dołącz iostream, aby wyświetlać komunikaty i błędy w konsoli)
#include <iostream>
// Binde fstream ein, um Dateien binär zu lesen und zu schreiben (Dołącz fstream, aby czytać i zapisywać pliki binarnie)
#include <fstream>
// Binde vector ein, um die Datei-Bytes dynamisch im Speicher zu halten (Dołącz vector, aby dynamicznie trzymać bajty pliku w pamięci)
#include <vector>
// Binde string ein, um Pfade, Modi und Schlüssel zu speichern (Dołącz string, aby przechowywać ścieżki, tryby i klucze)
#include <string>
// Binde cstdint ein, damit wir exakte Typen wie uint64_t für den Hash haben (Dołącz cstdint, aby mieć dokładne typy jak uint64_t dla hasza)
#include <cstdint>

// Konstante für die Länge des Hash-Headers in Bytes (8 Bytes = 64 Bit) (Stała dla długości nagłówka hasza w bajtach - 8 bajtów = 64 bity)
constexpr size_t HASH_HEADER_SIZE = sizeof(uint64_t);

// Berechnet einen 64-Bit-FNV-1a-Hash aus einem Text (kein echtes SHA-256, aber ohne externe Lib) (Oblicza 64-bitowy hasz FNV-1a z tekstu - nie prawdziwe SHA-256, ale bez zewnętrznej biblioteki)
uint64_t computeKeyHash(const std::string& key) {
    // Startwert (Offset Basis) des FNV-1a-Algorithmus (Wartość początkowa algorytmu FNV-1a)
    uint64_t hash = 14695981039346656037ULL;
    // Primzahl-Multiplikator des FNV-1a-Algorithmus (Mnożnik - liczba pierwsza algorytmu FNV-1a)
    constexpr uint64_t fnvPrime = 1099511628211ULL;

    // Gehe durch jedes Zeichen des Schlüssels (Przejdź przez każdy znak klucza)
    for (unsigned char c : key) {
        // Verknüpfe den aktuellen Hash mit dem Zeichen per XOR (Połącz bieżący hasz ze znakiem przez XOR)
        hash ^= static_cast<uint64_t>(c);
        // Multipliziere mit der FNV-Primzahl für bessere Verteilung (Pomnóż przez liczbę pierwszą FNV dla lepszego rozkładu)
        hash *= fnvPrime;
    }

    // Gib den fertigen 64-Bit-Hash zurück (Zwróć gotowy 64-bitowy hasz)
    return hash;
}

// Wandelt einen 64-Bit-Hash in 8 Bytes (Little-Endian) für den Datei-Header um (Zamienia 64-bitowy hasz na 8 bajtów w nagłówku pliku)
std::vector<unsigned char> hashToBytes(uint64_t hash) {
    // Erstelle einen Vektor mit genau 8 Bytes (Utwórz wektor o rozmiarze dokładnie 8 bajtów)
    std::vector<unsigned char> bytes(HASH_HEADER_SIZE);
    // Extrahiere jedes Byte einzeln durch Bit-Shifts (Wyciągnij każdy bajt po kolei przez przesunięcia bitowe)
    for (size_t i = 0; i < HASH_HEADER_SIZE; ++i) {
        // Schiebe den Hash um i*8 Bits nach rechts und maskiere das unterste Byte (Przesuń hasz o i*8 bitów w prawo i zamaskuj najmłodszy bajt)
        bytes[i] = static_cast<unsigned char>((hash >> (i * 8)) & 0xFFU);
    }
    // Gib die Header-Bytes zurück (Zwróć bajty nagłówka)
    return bytes;
}

// Liest 8 Header-Bytes zurück in einen 64-Bit-Hash (Odczytuje 8 bajtów nagłówka z powrotem do 64-bitowego hasza)
uint64_t bytesToHash(const unsigned char* bytes) {
    // Starte mit 0 (Zacznij od 0)
    uint64_t hash = 0;
    // Setze jedes Byte an seine ursprüngliche Bit-Position (Ustaw każdy bajt na jego pierwotnej pozycji bitowej)
    for (size_t i = 0; i < HASH_HEADER_SIZE; ++i) {
        // Schiebe das Byte nach links und füge es per OR hinzu (Przesuń bajt w lewo i dodaj go przez OR)
        hash |= (static_cast<uint64_t>(bytes[i]) << (i * 8));
    }
    // Gib den rekonstruierten Hash zurück (Zwróć odtworzony hasz)
    return hash;
}

// Verschlüsselt oder entschlüsselt eine Datei inklusive Hash-Header-Prüfung (Szyfruje lub deszyfruje plik wraz ze sprawdzeniem nagłówka hasza)
bool processFile(const std::string& mode, const std::string& inputPath, const std::string& outputPath, const std::string& key) {
    // Prüfe zuerst, ob der Schlüssel nicht leer ist (Najpierw sprawdź, czy klucz nie jest pusty)
    if (key.empty()) {
        // Melde den fehlenden Schlüssel (Zgłoś brak klucza)
        std::cerr << "Fehler: Der Schluessel darf nicht leer sein.\n";
        // Beende mit Fehler (Zakończ błędem)
        return false;
    }

    // Öffne die Eingabedatei im Binärmodus (Otwórz plik wejściowy w trybie binarnym)
    std::ifstream inputFile(inputPath, std::ios::binary);
    // Prüfe, ob das Öffnen geklappt hat (Sprawdź, czy otwarcie się udało)
    if (!inputFile.is_open()) {
        // Melde den Lesefehler (Zgłoś błąd otwarcia)
        std::cerr << "Fehler: Konnte Eingabedatei nicht oeffnen: " << inputPath << "\n";
        // Beende mit Fehler (Zakończ błędem)
        return false;
    }

    // Bestimme die Gesamtgröße der Eingabedatei (Ustal całkowity rozmiar pliku wejściowego)
    inputFile.seekg(0, std::ios::end);
    // Speichere die Größe in Bytes (Zapisz rozmiar w bajtach)
    const std::streamsize fileSize = inputFile.tellg();
    // Gehe zurück an den Anfang (Wróć na początek pliku)
    inputFile.seekg(0, std::ios::beg);

    // Prüfe auf ungültige Dateigröße (Sprawdź nieprawidłowy rozmiar pliku)
    if (fileSize < 0) {
        // Melde den Fehler (Zgłoś błąd)
        std::cerr << "Fehler: Ungueltige Dateigroesse.\n";
        // Beende mit Fehler (Zakończ błędem)
        return false;
    }

    // Lese die gesamte Eingabedatei in einen Vektor (Wczytaj cały plik wejściowy do wektora)
    std::vector<unsigned char> inputData(static_cast<size_t>(fileSize));
    // Lese nur bei nicht-leerer Datei (Czytaj tylko gdy plik nie jest pusty)
    if (fileSize > 0) {
        // Kopiere Bytes in den Puffer (Skopiuj bajty do bufora)
        inputFile.read(reinterpret_cast<char*>(inputData.data()), fileSize);
        // Prüfe den Stream-Status (Sprawdź stan strumienia)
        if (!inputFile) {
            // Melde Lesefehler (Zgłoś błąd odczytu)
            std::cerr << "Fehler: Beim Lesen der Datei ist ein Problem aufgetreten.\n";
            // Beende mit Fehler (Zakończ błędem)
            return false;
        }
    }
    // Schließe die Eingabedatei (Zamknij plik wejściowy)
    inputFile.close();

    // Berechne den Hash des eingegebenen Schlüssels (Oblicz hasz podanego klucza)
    const uint64_t expectedKeyHash = computeKeyHash(key);
    // Speichere die Schlüssellänge für Modulo (Zapisz długość klucza dla modulo)
    const size_t keyLength = key.size();

    // Bereite den Ausgabepuffer vor (Przygotuj bufor wyjściowy)
    std::vector<unsigned char> outputData;

    // Zweig für Verschlüsselung (Gałąź dla szyfrowania)
    if (mode == "encrypt") {
        // Wandle den Schlüssel-Hash in 8 Header-Bytes um (Zamień hasz klucza na 8 bajtów nagłówka)
        std::vector<unsigned char> header = hashToBytes(expectedKeyHash);
        // Reserviere Platz für Header + Nutzdaten (Zarezerwuj miejsce na nagłówek + dane)
        outputData.reserve(header.size() + inputData.size());
        // Hänge den Header an den Anfang an (Dopisz nagłówek na początku)
        outputData.insert(outputData.end(), header.begin(), header.end());

        // Verschlüssele jedes Byte der Nutzdaten mit XOR (Zaszyfruj każdy bajt danych przez XOR)
        for (size_t i = 0; i < inputData.size(); ++i) {
            // Wähle passendes Schlüsselbyte (Wybierz odpowiedni bajt klucza)
            const unsigned char keyByte = static_cast<unsigned char>(key[i % keyLength]);
            // Hänge XOR-verschlüsseltes Byte an (Dopisz bajt zaszyfrowany przez XOR)
            outputData.push_back(inputData[i] ^ keyByte);
        }
    } else {
        // Zweig für Entschlüsselung: Prüfe, ob überhaupt ein Header vorhanden ist (Gałąź deszyfrowania: sprawdź, czy w ogóle jest nagłówek)
        if (inputData.size() < HASH_HEADER_SIZE) {
            // Melde zu kurze Datei (Zgłoś zbyt krótki plik)
            std::cerr << "Fehler: Datei ist zu klein fuer einen gueltigen Hash-Header.\n";
            // Beende mit Fehler (Zakończ błędem)
            return false;
        }

        // Lese den gespeicherten Hash aus den ersten 8 Bytes (Odczytaj zapisany hasz z pierwszych 8 bajtów)
        const uint64_t storedKeyHash = bytesToHash(inputData.data());

        // Vergleiche gespeicherten Hash und Hash des aktuellen Schlüssels (Porównaj zapisany hasz z haszem podanego klucza)
        if (storedKeyHash != expectedKeyHash) {
            // Warne bei falschem Schlüssel oder manipuliertem Header (Ostrzeż o złym kluczu lub zmienionym nagłówku)
            std::cerr << "Fehler: Hash-Check fehlgeschlagen! Falscher Schluessel oder beschaedigter Header.\n";
            // Breche ab, ohne die Ausgabedatei zu schreiben (Przerwij bez zapisywania pliku wyjściowego)
            return false;
        }

        // Nutzdaten beginnen nach den 8 Header-Bytes (Dane użytkowe zaczynają się po 8 bajtach nagłówka)
        const size_t payloadSize = inputData.size() - HASH_HEADER_SIZE;
        // Reserviere Platz für die entschlüsselten Bytes (Zarezerwuj miejsce na odszyfrowane bajty)
        outputData.resize(payloadSize);

        // Entschlüssele jedes Byte mit demselben XOR-Schlüssel (Odszyfruj każdy bajt tym samym kluczem XOR)
        for (size_t i = 0; i < payloadSize; ++i) {
            // Wähle passendes Schlüsselbyte (Wybierz odpowiedni bajt klucza)
            const unsigned char keyByte = static_cast<unsigned char>(key[i % keyLength]);
            // Wende XOR auf den Nutzdaten-Byte nach dem Header an (Zastosuj XOR na bajcie danych po nagłówku)
            outputData[i] = inputData[HASH_HEADER_SIZE + i] ^ keyByte;
        }
    }

    // Öffne die Ausgabedatei im Binärmodus (Otwórz plik wyjściowy w trybie binarnym)
    std::ofstream outputFile(outputPath, std::ios::binary);
    // Prüfe, ob die Datei erstellt werden konnte (Sprawdź, czy udało się utworzyć plik)
    if (!outputFile.is_open()) {
        // Melde Schreibfehler (Zgłoś błąd zapisu)
        std::cerr << "Fehler: Konnte Ausgabedatei nicht erstellen: " << outputPath << "\n";
        // Beende mit Fehler (Zakończ błędem)
        return false;
    }

    // Schreibe den gesamten Ausgabepuffer in die Datei (Zapisz cały bufor wyjściowy do pliku)
    if (!outputData.empty()) {
        // Schreibe alle Bytes (Zapisz wszystkie bajty)
        outputFile.write(reinterpret_cast<const char*>(outputData.data()), static_cast<std::streamsize>(outputData.size()));
        // Prüfe den Stream-Status (Sprawdź stan strumienia)
        if (!outputFile) {
            // Melde Schreibfehler (Zgłoś błąd zapisu)
            std::cerr << "Fehler: Beim Schreiben der Ausgabedatei ist ein Problem aufgetreten.\n";
            // Beende mit Fehler (Zakończ błędem)
            return false;
        }
    }
    // Schließe die Ausgabedatei (Zamknij plik wyjściowy)
    outputFile.close();

    // Signalisiere Erfolg (Zasygnalizuj sukces)
    return true;
}

// Zeige die korrekte CLI-Syntax an (Wyświetl poprawną składnię CLI)
void printUsage() {
    // Gib Hilfe aus (Wypisz pomoc)
    std::cout << "Verwendung:\n"
              << "  xor_encryptor <encrypt|decrypt> <eingabe> <ausgabe> <schluessel>\n";
}

// Einstiegspunkt des Programms (Punkt wejścia programu)
int main(int argc, char* argv[]) {
    // Prüfe die Anzahl der Argumente (Sprawdź liczbę argumentów)
    if (argc != 5) {
        // Zeige Hilfe (Wyświetl pomoc)
        printUsage();
        // Beende mit Fehlercode 1 (Zakończ z kodem błędu 1)
        return 1;
    }

    // Lese Modus, Pfade und Schlüssel aus argv (Odczytaj tryb, ścieżki i klucz z argv)
    const std::string mode = argv[1];
    const std::string inputPath = argv[2];
    const std::string outputPath = argv[3];
    const std::string key = argv[4];

    // Prüfe den Modus (Sprawdź tryb)
    if (mode != "encrypt" && mode != "decrypt") {
        // Melde ungültigen Modus (Zgłoś nieprawidłowy tryb)
        std::cerr << "Fehler: Unbekannter Modus '" << mode << "'. Nutze 'encrypt' oder 'decrypt'.\n";
        // Beende mit Fehlercode 1 (Zakończ z kodem błędu 1)
        return 1;
    }

    // Führe die Operation mit Hash-Prüfung aus (Wykonaj operację ze sprawdzeniem hasza)
    if (!processFile(mode, inputPath, outputPath, key)) {
        // Beende bei Fehler (Zakończ przy błędzie)
        return 1;
    }

    // Bestätige den Erfolg (Potwierdź sukces)
    std::cout << (mode == "encrypt" ? "Verschluesselt (mit Header-Hash): " : "Entschluesselt (Hash OK): ")
              << outputPath << "\n";
    // Gib 0 für Erfolg zurück (Zwróć 0 dla sukcesu)
    return 0;
}
