# Cinematch - Sistem Inteligent de Recomandare Filme

## Prezentare

Cinematch este o aplicație C++20 care consumă TMDB API și oferă recomandări personalizate de filme printr-o interfață conversațională de tip chatbot. Utilizatorul trece printr-un flux de filtrare bazat pe genuri, stare, durată și rating minim, iar selecția finală este rafinată printr-un algoritm de similitudine Jaccard optimizat.

Proiectul este construit cu accent pe:

- arhitectură clară, separată pe responsabilități
- gestiune sigură a memoriei prin Smart Pointers
- cost predictibil pentru operațiile de recomandare
- cod modern C++20, ușor de extins

## Funcționalități

- descărcarea filmelor populare din TMDB
- interfață chatbot pentru colectarea preferințelor utilizatorului
- filtrare multi-criteriu după:
  - genuri
  - mood / vibe
  - durată
  - rating minim
- recomandări finale pe baza similarității dintre filme

## Stack Tehnologic

- `C++20`
- `CMake`
- `libcurl` pentru HTTP client
- `nlohmann/json` pentru parsare JSON
- `std::shared_ptr` și `std::weak_ptr` pentru ownership și lifetime safety
- `std::optional` pentru date care pot lipsi, cum este `runtime`
- `std::bitset<64>` pentru optimizarea similarității pe genuri

## Arhitectură

### `Movie`

Modelul de domeniu pentru filme. Păstrează metadatele esențiale și expune logica de similaritate între două filme.

### `ApiClient`

Responsabil pentru comunicarea cu TMDB API, parsarea răspunsurilor JSON și construirea pool-ului de filme.

### `FilterEngine`

Aplică filtre succesive peste colecția de filme fără a transfera ownership-ul obiectelor.

### `Recommender`

Calculează top recomandări folosind similitudinea Jaccard și un max-heap pentru selecția eficientă a celor mai apropiate rezultate.

### `Chatbot`

Orchestrează conversația cu utilizatorul și combină filtrarea cu logica finală de recomandare.

## Highlights Tehnice

### Similaritate Jaccard optimizată cu Bitsets

În locul unor structuri dinamice cu alocări repetate, proiectul folosește `std::bitset<64>` pentru a reprezenta genurile. Similaritatea este calculată prin operații bitwise `&` și `|`, urmate de `.count()`.

Avantaje:

- fără alocări pe heap la fiecare comparație
- cost predictibil și mic
- potrivit pentru scenarii cu resurse limitate

### Gestiune sigură a memoriei

Pool-ul principal de filme este păstrat prin `std::shared_ptr<Movie>`, iar componentele care doar observă obiectele folosesc `std::weak_ptr<Movie>`. Astfel:

- nu există ownership accidental duplicat prin pointeri raw
- obiectele expirate sunt detectate sigur prin `lock()`
- designul previne `use-after-free`

### Error Handling mai robust

Clientul API tratează:

- erori de transport din `libcurl`
- coduri HTTP invalide
- erori de parsare JSON prin `try/catch`

## Cerințe

Pentru build și rulare ai nevoie de:

- macOS
- un compilator cu suport pentru C++20
- `cmake`
- `libcurl`
- `nlohmann/json`
- o cheie validă TMDB API

## Instalare pe macOS

Instalează dependențele cu Homebrew:

```bash
brew install cmake curl nlohmann-json
```

## Build

```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
```

## Configurare

Aplicația citește cheia TMDB din variabila de mediu `TMDB_API_KEY`.

```bash
export TMDB_API_KEY="API_KEY"
```

## Rulare

```bash
./cmake-build-debug/Cinematch
```

## Structura Proiectului

```text
Cinematch/
├── ApiClient.cpp
├── ApiClient.h
├── Chatbot.cpp
├── Chatbot.h
├── FilterEngine.cpp
├── FilterEngine.h
├── Recommender.cpp
├── Recommender.h
├── movie.cpp
├── movie.h
├── main.cpp
├── CMakeLists.txt
└── README.md
```

## Idei de Extindere

- caching local pentru răspunsurile TMDB
- suport pentru mai multe surse de recomandare
- scor hibrid între genuri, rating și cuvinte-cheie
- paralelizarea request-urilor pentru îmbunătățirea timpului de răspuns

## Licență

Acest proiect poate fi publicat și extins liber în scop educațional sau ca proiect de portofoliu.
