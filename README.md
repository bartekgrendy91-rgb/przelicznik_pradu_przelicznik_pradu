<img width="1680" height="1050" alt="image" src="https://github.com/user-attachments/assets/61eafb3e-4d18-4eec-abab-db5668ad76b2" /><img width="1680" height="1050" alt="image" src="https://github.com/user-attachments/assets/c6c98a2f-265b-4359-89a0-d72e8921f9a5" /># przelicznik_pradu_przelicznik_pradu
Program który, mierzy pomiar zużycia prądu-, zamysł utworzony z chatgpt w 2025 roku. Teraz doczekał się aktualizacji i nowego wyglądu. 
O projekcie

PRZELICZNIK PRĄDU to aplikacja komputerowa napisana w języku C++, służąca do szacowania zużycia energii elektrycznej oraz obliczania kosztów pracy urządzeń.

Projekt powstał jako eksperyment programistyczny z wykorzystaniem sztucznej inteligencji ChatGPT. Jego celem jest stworzenie praktycznego, prostego i czytelnego narzędzia dla użytkowników komputerów Windows.

⚡ Funkcje programu

▶️ START – rozpoczęcie naliczania czasu i kosztów.

⏸️ PAUZA – chwilowe zatrzymanie naliczania.

⏹️ STOP – zakończenie pomiaru.

⏱️ Zegar – wyświetlanie czasu pracy urządzenia.

🔌 Moc urządzenia – możliwość ustawienia mocy w watach (W).

💰 Stawka za energię – możliwość wpisania ceny za 1 kWh.

📊 Zużycie energii – automatyczne obliczanie zużycia w kWh.

💵 Koszt pracy – bieżące szacowanie kosztów w PLN.

🏢 Dostawca energii – możliwość wpisania nazwy dostawcy prądu.

🛠️ Technologie

C++

Windows API (WinAPI)

Windows Controls

Chrono – pomiar czasu

Visual Studio / kompatybilny kompilator C++

📐 Sposób obliczania

Program wykorzystuje następujące wzory:

Zużycie energii:

kWh = (Moc urządzenia × Czas pracy) / 1000

Koszt energii:

Koszt = Zużycie energii × Cena za 1 kWh

Wyniki są szacunkowe i zależą od wprowadzonych danych.

📂 Struktura projektu

PRZELICZNIK/
│
├── main.cpp
└── README.md

💻 Uruchomienie

Pobierz repozytorium z GitHuba.

Otwórz plik main.cpp w środowisku obsługującym C++ i Windows API.

Skompiluj program z odpowiednimi bibliotekami systemowymi.

Uruchom wygenerowany plik EXE.

🚧 Status projektu

Wersja: 1.08.2027

Status: Projekt rozwijany.

Program jest przeznaczony do szacowania kosztów energii na podstawie zadanej mocy urządzenia i ceny energii. Nie zastępuje profesjonalnego licznika energii elektrycznej.

👨‍💻 Autor

BartekLive

GitHub: @bartekgrendy91-rgb

Projekt stworzony z pasji do technologii, programowania i eksperymentowania ze sztuczną inteligencją.

<p align="center">
  ⚡ <strong>PRZELICZNIK PRĄDU – BartekLive</strong> ⚡
  <br>
  <em>Technologia, energia i programowanie w jednym miejscu.</em>
</p>
