// Binde die iostream-Bibliothek ein, damit wir Texte in der Konsole ausgeben können (Dołącz bibliotekę iostream, aby móc wypisywać tekst w konsoli)
#include <iostream>
// Binde die fstream-Bibliothek ein, um Dateien zu lesen und zu schreiben (Dołącz bibliotekę fstream, aby czytać i zapisywać pliki)
#include <fstream>
// Binde die vector-Bibliothek ein, damit wir eine dynamische Liste von Bytes nutzen können (Dołącz bibliotekę vector, aby móc używać dynamicznej listy bajtów)
#include <vector>
// Binde die string-Bibliothek ein, um Texte wie Dateinamen oder Passwörter zu speichern (Dołącz bibliotekę string, aby przechowywać teksty takie jak nazwy plików czy hasła)
#include <string>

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