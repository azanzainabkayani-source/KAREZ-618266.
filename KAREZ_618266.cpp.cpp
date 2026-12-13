#include <iostream>
#include <iomanip>
using namespace std;

// ============================================================
// BasinStore - holds the map and water data
// ============================================================
struct BasinStore
{
    char map[30][30];
    int rows;
    int cols;
    long long water[900];
    int count;

    BasinStore() : rows(0), cols(0), count(0) {}
};

// ============================================================
// Forward declarations
// ============================================================
void calculateParams(int id, int p[]);
void makeSMSReport(int id, int rows, int cols,
                   char basinMap[][30], char report[],
                   int &length, long long &hash);

long long displayPart2(int id, int p[], char type[],
                       long long demand[], long long totalDemand);
long long displayPart3(int id, int p[]);
long long displayPart4(int id, int p[], BasinStore &store);
long long displayPart5Signature(int id, int p[]);
long long displayP6Signature(int id, int n,
                             int row[], int col[],
                             long long demand[],
                             BasinStore &store);

void displayBasinSupply(int n, char codes[][7],
                        int row[], int col[],
                        long long demand[],
                        BasinStore &store);

// ============================================================
// String utilities
// ============================================================
int myLength(char text[])
{
    int i = 0;
    while (text[i] != '\0') i++;
    return i;
}

void toUpperCase(char text[])
{
    int i = 0;
    while (text[i] != '\0')
    {
        if (text[i] >= 'a' && text[i] <= 'z')
            text[i] = text[i] - 32;
        i++;
    }
}

int myCompare(char first[], const char second[])
{
    int i = 0;
    while (first[i] != '\0' && second[i] != '\0')
    {
        if (first[i] != second[i]) return 1;
        i++;
    }
    if (first[i] == second[i]) return 0;
    return 1;
}

void myCopy(char destination[], char source[])
{
    int i = 0;
    while (source[i] != '\0')
    {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

int splitCommand(char line[], char first[],
                 char second[], char third[])
{
    int i = 0, j = 0, count = 0;
    first[0] = second[0] = third[0] = '\0';
    while (line[i] != '\0')
    {
        while (line[i] == ' ') i++;
        if (line[i] == '\0') break;
        j = 0;
        count++;
        while (line[i] != ' ' && line[i] != '\0')
        {
            if (count == 1) first[j] = line[i];
            else if (count == 2) second[j] = line[i];
            else if (count == 3) third[j] = line[i];
            i++;
            j++;
        }
        if (count == 1) first[j] = '\0';
        else if (count == 2) second[j] = '\0';
        else if (count == 3) third[j] = '\0';
    }
    return count;
}

int textToNumber(char text[], int &valid)
{
    int number = 0, i = 0;
    valid = 1;
    if (text[0] == '\0') { valid = 0; return 0; }
    while (text[i] != '\0')
    {
        if (text[i] < '0' || text[i] > '9') { valid = 0; return 0; }
        int digit = text[i] - '0';
        if (number > 214748364 ||
            (number == 214748364 && digit > 7)) { valid = 0; return 0; }
        number = number * 10 + digit;
        i++;
    }
    return number;
}

int getCommandNumber(char command[])
{
    if (myCompare(command, "ID") == 0) return 1;
    if (myCompare(command, "PARAMS") == 0) return 2;
    if (myCompare(command, "PEOPLE") == 0) return 3;
    if (myCompare(command, "SHARE") == 0) return 4;
    if (myCompare(command, "TANKER") == 0) return 5;
    if (myCompare(command, "MAP") == 0) return 6;
    if (myCompare(command, "PIPES") == 0) return 7;
    if (myCompare(command, "REPORT") == 0) return 8;
    if (myCompare(command, "FIND") == 0) return 9;
    if (myCompare(command, "TESTMAP") == 0) return 10;
    if (myCompare(command, "TESTPIPES") == 0) return 11;
    if (myCompare(command, "ALL") == 0) return 12;
    if (myCompare(command, "SIGN") == 0) return 13;
    if (myCompare(command, "HELP") == 0) return 14;
    if (myCompare(command, "QUIT") == 0) return 15;
    return 0;
}

int isValidID(int id)
{
    if (id >= 0 && id <= 999999) return 1;
    return 0;
}

int prepareID(int id, int p[])
{
    if (isValidID(id) == 0) return 0;
    calculateParams(id, p);
    return 1;
}

void displayHelp()
{
    cout << "\n========== KAREZ-26 COMMANDS ==========\n";
    cout << "ID n          - Set the student ID\n";
    cout << "PARAMS        - Display all parameters\n";
    cout << "PEOPLE        - Display mohalla information\n";
    cout << "SHARE         - Display water sharing\n";
    cout << "TANKER        - Display tanker allocation\n";
    cout << "MAP           - Display the water flow map\n";
    cout << "PIPES         - Display pipe network\n";
    cout << "REPORT        - Display the complete report\n";
    cout << "FIND code     - Find a mohalla by code\n";
    cout << "TESTMAP r c   - Test a custom map\n";
    cout << "TESTPIPES n m - Test a custom pipe network\n";
    cout << "ALL           - Display all assignment parts\n";
    cout << "SIGN          - Display signatures\n";
    cout << "HELP          - Display this help screen\n";
    cout << "QUIT          - Exit the program\n";
    cout << "=======================================\n";
}

void displayError(int errorCode)
{
    switch (errorCode)
    {
        case 1: cout << "ERROR: unknown command\n"; break;
        case 2: cout << "ERROR: missing value\n"; break;
        case 3: cout << "ERROR: bad number\n"; break;
        case 4: cout << "ERROR: ID must be from 0 to 999999\n"; break;
        case 5: cout << "ERROR: give ID first\n"; break;
    }
}

// ============================================================
// Parameters and signatures
// ============================================================
void calculateParams(int id, int p[])
{
    p[0] = 12 + id % 7;
    p[1] = 40 + id % 31;
    p[2] = id % 2;
    p[3] = 10 + id % 6;
    p[4] = 12000 + 500 * (id % 13);
    p[5] = 12 + id % 5;
    p[6] = 16 + (id / 10) % 7;
    p[7] = 5 + (id / 100) % 3;
    p[8] = id % 8;
    p[9] = 2 + (id / 1000) % 3;
    p[10] = 3 + (id / 10000) % 4;
    p[11] = 6 + (id / 7) % 3;
    p[12] = 20 + id % 11;
}

long long nextRandom(long long &state)
{
    state = (state * 48271) % 2147483647;
    return state;
}

int rnd(long long &state, int lo, int hi)
{
    return lo + (int)(nextRandom(state) % (hi - lo + 1));
}

void startPart(long long &state, int id, int part)
{
    state = id * 10LL + part;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

void addSignature(long long &signature, long long value)
{
    signature = (signature * 31 + value) % 1000000007;
}

long long calculateP0Signature(int p[])
{
    long long signature = 0;
    for (int i = 0; i < 13; i++) addSignature(signature, p[i]);
    return signature;
}

void displayPart0(int id)
{
    int p[13];
    calculateParams(id, p);
    cout << "\nCMS ID: " << id << "\n";
    cout << "Personal Parameters:\n";
    cout << "N   = " << p[0] << "\n";
    cout << "PCT = " << p[1] << "\n";
    cout << "VAR = " << p[2] << "\n";
    cout << "M   = " << p[3] << "\n";
    cout << "Q   = " << p[4] << "\n";
    cout << "R   = " << p[5] << "\n";
    cout << "C   = " << p[6] << "\n";
    cout << "SM  = " << p[7] << "\n";
    cout << "DIR = " << p[8] << "\n";
    cout << "KW  = " << p[9] << "\n";
    cout << "KB  = " << p[10] << "\n";
    cout << "NR  = " << p[11] << "\n";
    cout << "K   = " << p[12] << "\n";
    cout << "P0 Signature = " << calculateP0Signature(p) << "\n";
}

// ============================================================
// Part 1 - Mohallas
// ============================================================
char chooseType(int t)
{
    if (t <= 8) return 'H';
    else if (t <= 20) return 'S';
    else if (t <= 40) return 'F';
    else return 'R';
}

int minimumSize(char type)
{
    if (type == 'H') return 50;
    if (type == 'S') return 200;
    if (type == 'F') return 5;
    return 300;
}

int maximumSize(char type)
{
    if (type == 'H') return 400;
    if (type == 'S') return 1500;
    if (type == 'F') return 60;
    return 6000;
}

int litresPerUnit(char type)
{
    if (type == 'H') return 120;
    if (type == 'S') return 20;
    if (type == 'F') return 3000;
    return 75;
}

bool codeAlreadyUsed(char codes[][7], int count, char code[])
{
    for (int i = 0; i < count; i++)
    {
        int j = 0;
        while (j < 6 && codes[i][j] == code[j]) j++;
        if (j == 6) return true;
    }
    return false;
}

void generateCode(long long &state, char codes[][7],
                  int count, char code[])
{
    do
    {
        code[0] = 'A' + rnd(state, 0, 25);
        code[1] = 'A' + rnd(state, 0, 25);
        code[2] = '-';
        int number = rnd(state, 100, 999);
        code[3] = '0' + number / 100;
        code[4] = '0' + (number / 10) % 10;
        code[5] = '0' + number % 10;
        code[6] = '\0';
    } while (codeAlreadyUsed(codes, count, code));
}

void generateMohallas(int id, int p[], char type[],
                      int size[], char codes[][7],
                      int row[], int col[], long long demand[])
{
    long long state;
    startPart(state, id, 1);
    for (int i = 0; i < p[0]; i++)
    {
        int t = rnd(state, 1, 100);
        type[i] = chooseType(t);
        size[i] = rnd(state, minimumSize(type[i]),
                      maximumSize(type[i]));
        generateCode(state, codes, i, codes[i]);
        row[i] = rnd(state, 0, 99);
        col[i] = rnd(state, 0, 99);
        demand[i] = (long long)size[i] * litresPerUnit(type[i]);
    }
}

int typeNumber(char type)
{
    if (type == 'H') return 1;
    if (type == 'S') return 2;
    if (type == 'R') return 3;
    return 4;
}

long long calculateTotalDemand(int n, long long demand[])
{
    long long total = 0;
    for (int i = 0; i < n; i++) total += demand[i];
    return total;
}

long long calculateP1Signature(int n, char type[],
                               int size[], char codes[][7],
                               int row[], int col[],
                               long long demand[], long long total)
{
    long long signature = 0;
    for (int i = 0; i < n; i++)
    {
        addSignature(signature, typeNumber(type[i]));
        addSignature(signature, size[i]);
        for (int j = 0; j < 6; j++)
            addSignature(signature, (int)codes[i][j]);
        addSignature(signature, row[i]);
        addSignature(signature, col[i]);
        addSignature(signature, demand[i]);
    }
    addSignature(signature, total);
    return signature;
}

void printPeople(int n, char type[], int size[],
                 char codes[][7], int row[], int col[],
                 long long demand[], long long total)
{
    cout << "\nPART 1: PEOPLE OF THE VALLEY\n";
    cout << left << setw(6) << "No."
         << setw(10) << "Code"
         << setw(8) << "Type"
         << setw(10) << "Size"
         << setw(16) << "Demand"
         << "Location\n";
    for (int i = 0; i < n; i++)
    {
        cout << left << setw(6) << i + 1
             << setw(10) << codes[i]
             << setw(8) << type[i]
             << setw(10) << size[i]
             << setw(16) << demand[i]
             << "(" << row[i] << ", " << col[i] << ")\n";
    }
    char order[4] = {'H', 'S', 'R', 'F'};
    cout << "\nTYPE SUMMARY\n";
    for (int k = 0; k < 4; k++)
    {
        int count = 0;
        long long typeDemand = 0;
        for (int i = 0; i < n; i++)
        {
            if (type[i] == order[k])
            { count++; typeDemand += demand[i]; }
        }
        cout << order[k] << ": " << count
             << " mohallas, demand = " << typeDemand << " litres\n";
    }
    cout << "\nTotal Valley Demand D = " << total << "\n";
    cout << "P1 SIGNATURE = "
         << calculateP1Signature(n, type, size, codes,
                                 row, col, demand, total) << "\n";
}

// ============================================================
// Part 2 - Policies
// ============================================================
int priority(char type)
{
    if (type == 'H') return 1;
    if (type == 'S') return 2;
    if (type == 'R') return 3;
    return 4;
}

bool comesBefore(int a, int b, char type[],
                 long long demand[], int var)
{
    if (priority(type[a]) != priority(type[b]))
        return priority(type[a]) < priority(type[b]);
    if (demand[a] != demand[b])
    {
        if (var == 0) return demand[a] < demand[b];
        return demand[a] > demand[b];
    }
    return a < b;
}

void sortServingOrder(int n, int order[], char type[],
                      long long demand[], int var)
{
    for (int i = 0; i < n; i++) order[i] = i;
    for (int i = 0; i < n - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < n; j++)
        {
            if (comesBefore(order[j], order[best],
                            type, demand, var))
                best = j;
        }
        int temp = order[i];
        order[i] = order[best];
        order[best] = temp;
    }
}

void policyA(int n, int order[], long long demand[],
             long long allocation[], long long water)
{
    for (int i = 0; i < n; i++) allocation[i] = 0;
    for (int i = 0; i < n; i++)
    {
        int person = order[i];
        if (water >= demand[person])
        {
            allocation[person] = demand[person];
            water -= demand[person];
        }
        else
        {
            allocation[person] = water;
            water = 0;
            break;
        }
    }
}

void policyB(int n, long long demand[],
             long long allocation[], long long water,
             long long totalDemand)
{
    long long remainder[20];
    long long used = 0;
    for (int i = 0; i < n; i++)
    {
        long long product = water * demand[i];
        allocation[i] = product / totalDemand;
        remainder[i] = product % totalDemand;
        used += allocation[i];
    }
    long long left = water - used;
    for (long long k = 0; k < left; k++)
    {
        int best = -1;
        for (int i = 0; i < n; i++)
        {
            if (remainder[i] == -1) continue;
            if (best == -1 || remainder[i] > remainder[best])
                best = i;
        }
        if (best != -1)
        {
            allocation[best]++;
            remainder[best] = -1;
        }
    }
}

void policyC(int n, long long demand[],
             long long allocation[], long long water)
{
    for (int i = 0; i < n; i++) allocation[i] = 0;
    long long remaining = water;
    bool active[20];
    for (int i = 0; i < n; i++) active[i] = true;
    while (remaining > 0)
    {
        int count = 0;
        for (int i = 0; i < n; i++)
        {
            if (active[i] && allocation[i] < demand[i]) count++;
            else active[i] = false;
        }
        if (count == 0) break;
        long long share = remaining / count;
        if (share == 0)
        {
            for (int i = 0; i < n && remaining > 0; i++)
            {
                if (active[i])
                {
                    allocation[i]++;
                    remaining--;
                    if (allocation[i] == demand[i])
                        active[i] = false;
                }
            }
        }
        else
        {
            for (int i = 0; i < n; i++)
            {
                if (active[i])
                {
                    long long need = demand[i] - allocation[i];
                    long long give = share;
                    if (give > need) give = need;
                    allocation[i] += give;
                    remaining -= give;
                    if (allocation[i] == demand[i])
                        active[i] = false;
                }
            }
        }
    }
}

void calculateMeasures(int n, long long demand[],
                       long long allocation[], int measures[])
{
    measures[0] = 0; measures[1] = 0;
    measures[2] = 100; measures[3] = 0;
    int sumPercent = 0;
    for (int i = 0; i < n; i++)
    {
        if (allocation[i] == demand[i]) measures[0]++;
        if (allocation[i] == 0) measures[1]++;
        int percent = (int)(allocation[i] * 100 / demand[i]);
        if (percent < measures[2]) measures[2] = percent;
        sumPercent += percent;
    }
    measures[3] = sumPercent / n;
}

void sortDemands(int n, long long demand[], long long sorted[])
{
    for (int i = 0; i < n; i++) sorted[i] = demand[i];
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (sorted[j] > sorted[j + 1])
            {
                long long temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
}

int binaryCount(int n, long long sorted[],
                long long x, int &comparisons)
{
    int lo = 0, hi = n;
    comparisons = 0;
    while (lo < hi)
    {
        int mid = (lo + hi) / 2;
        comparisons++;
        if (sorted[mid] <= x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int linearCount(int n, long long sorted[],
                long long x, int &comparisons)
{
    int pos = 0;
    comparisons = 0;
    while (pos < n)
    {
        comparisons++;
        if (sorted[pos] > x) break;
        pos++;
    }
    return pos;
}

void printMeasures(char name, int measures[])
{
    cout << name << ": FULL = " << measures[0]
         << ", ZERO = " << measures[1]
         << ", MIN% = " << measures[2]
         << ", AVG% = " << measures[3] << "\n";
}

long long calculateP2Signature(int n, long long water,
                               long long a[], long long b[],
                               int ma[], int mb[],
                               long long x[], int answers[],
                               int bc[], int lc[])
{
    long long signature = 0;
    addSignature(signature, water);
    for (int i = 0; i < n; i++) addSignature(signature, a[i]);
    for (int i = 0; i < n; i++) addSignature(signature, b[i]);
    for (int i = 0; i < 4; i++) addSignature(signature, ma[i]);
    for (int i = 0; i < 4; i++) addSignature(signature, mb[i]);
    for (int i = 0; i < 3; i++)
    {
        addSignature(signature, x[i]);
        addSignature(signature, answers[i]);
        addSignature(signature, bc[i]);
        addSignature(signature, lc[i]);
    }
    return signature;
}

long long displayPart2(int id, int p[], char type[],
                       long long demand[], long long totalDemand)
{
    int n = p[0];
    long long water = totalDemand * p[1] / 100;
    int order[20];
    long long a[20], b[20], c[20];
    int ma[4], mb[4], mc[4];
    long long sorted[20];
    long long x[3];
    int answers[3], bc[3], lc[3];
    sortServingOrder(n, order, type, demand, p[2]);
    policyA(n, order, demand, a, water);
    policyB(n, demand, b, water, totalDemand);
    policyC(n, demand, c, water);
    calculateMeasures(n, demand, a, ma);
    calculateMeasures(n, demand, b, mb);
    calculateMeasures(n, demand, c, mc);
    sortDemands(n, demand, sorted);
    x[0] = water / n;
    x[1] = 50000;
    x[2] = 250000;
    for (int i = 0; i < 3; i++)
    {
        answers[i] = binaryCount(n, sorted, x[i], bc[i]);
        linearCount(n, sorted, x[i], lc[i]);
    }
    cout << "\nPART 2: WATER SHARING\n";
    cout << "Available water V = " << water << "\n";
    cout << "\nPolicy A serving order: ";
    for (int i = 0; i < n; i++) cout << order[i] + 1 << " ";
    cout << "\n\n";
    cout << left << setw(8) << "No."
         << setw(15) << "Demand"
         << setw(15) << "Policy A"
         << setw(15) << "Policy B"
         << "Policy C\n";
    for (int i = 0; i < n; i++)
    {
        cout << left << setw(8) << i + 1
             << setw(15) << demand[i]
             << setw(15) << a[i]
             << setw(15) << b[i]
             << c[i] << "\n";
    }
    cout << "\nPolicy Measures:\n";
    printMeasures('A', ma);
    printMeasures('B', mb);
    printMeasures('C', mc);
    cout << "\nSearch Results:\n";
    for (int i = 0; i < 3; i++)
    {
        cout << "X = " << x[i]
             << ", Answer = " << answers[i]
             << ", Binary comparisons = " << bc[i]
             << ", Linear comparisons = " << lc[i] << "\n";
    }
    long long sig = calculateP2Signature(n, water, a, b, ma, mb,
                                         x, answers, bc, lc);
    cout << "\nP2 SIGNATURE = " << sig << "\n";
    return sig;
}

// ============================================================
// Part 3 - Tanker
// ============================================================
void buildSuffix(int m, int priority[], int suffix[])
{
    suffix[m] = 0;
    for (int i = m - 1; i >= 0; i--)
        suffix[i] = suffix[i + 1] + priority[i];
}

void saveBest(int m, bool current[], bool best[])
{
    for (int i = 0; i < m; i++) best[i] = current[i];
}

void searchTanker(int i, int m, int size[], int priority[],
                  long long capacity, long long litres,
                  int points, int version, int suffix[],
                  bool current[], bool best[],
                  int &bestPoints, long long &bestLitres,
                  int &calls)
{
    calls++;
    if (version == 3 && points + suffix[i] < bestPoints) return;
    if (i == m)
    {
        if (litres <= capacity &&
            (points > bestPoints ||
            (points == bestPoints && litres < bestLitres)))
        {
            bestPoints = points;
            bestLitres = litres;
            saveBest(m, current, best);
        }
        return;
    }
    if (version == 1 || litres + size[i] <= capacity)
    {
        current[i] = true;
        searchTanker(i + 1, m, size, priority, capacity,
                     litres + size[i], points + priority[i],
                     version, suffix, current, best,
                     bestPoints, bestLitres, calls);
        current[i] = false;
    }
    searchTanker(i + 1, m, size, priority, capacity,
                 litres, points, version, suffix,
                 current, best, bestPoints, bestLitres, calls);
}

void runTankerVersion(int m, int size[], int priority[],
                      long long capacity, int version,
                      bool best[], int &bestPoints,
                      long long &bestLitres, int &calls)
{
    int suffix[20];
    bool current[20];
    bestPoints = 0;
    bestLitres = 0;
    calls = 0;
    for (int i = 0; i < m; i++)
    { current[i] = false; best[i] = false; }
    buildSuffix(m, priority, suffix);
    searchTanker(0, m, size, priority, capacity, 0, 0,
                 version, suffix, current, best,
                 bestPoints, bestLitres, calls);
}

void printChosen(int m, bool chosen[])
{
    bool first = true;
    for (int i = 0; i < m; i++)
    {
        if (chosen[i])
        {
            if (!first) cout << ", ";
            cout << i + 1;
            first = false;
        }
    }
    if (first) cout << "None";
}

long long calculateP3Signature(
    int m, int size[], int priority[], bool best[],
    int bestPoints, long long bestLitres,
    int calls1, int calls2, int calls3,
    long long q4, bool smallBest[],
    int smallPoints, long long smallLitres,
    int smallCalls)
{
    long long signature = 0;
    for (int i = 0; i < m; i++)
    {
        addSignature(signature, size[i]);
        addSignature(signature, priority[i]);
    }
    for (int i = 0; i < m; i++)
        if (best[i]) addSignature(signature, i + 1);
    addSignature(signature, bestPoints);
    addSignature(signature, bestLitres);
    addSignature(signature, calls1);
    addSignature(signature, calls2);
    addSignature(signature, calls3);
    addSignature(signature, q4);
    for (int i = 0; i < 4; i++)
        if (smallBest[i]) addSignature(signature, i + 1);
    addSignature(signature, smallPoints);
    addSignature(signature, smallLitres);
    addSignature(signature, smallCalls);
    return signature;
}

void generateRequests(int id, int m, int size[], int priority[])
{
    long long state;
    startPart(state, id, 3);
    for (int i = 0; i < m; i++)
    {
        size[i] = rnd(state, 10, 90) * 100;
        priority[i] = rnd(state, 1, 9);
    }
}

bool sameGroup(int m, bool a[], bool b[])
{
    for (int i = 0; i < m; i++)
        if (a[i] != b[i]) return false;
    return true;
}

long long displayPart3(int id, int p[])
{
    int m = p[3];
    long long capacity = p[4];
    int size[20], priority[20];
    bool best1[20], best2[20], best3[20];
    int points1, points2, points3;
    long long litres1, litres2, litres3;
    int calls1, calls2, calls3;
    generateRequests(id, m, size, priority);
    runTankerVersion(m, size, priority, capacity, 1,
                     best1, points1, litres1, calls1);
    runTankerVersion(m, size, priority, capacity, 2,
                     best2, points2, litres2, calls2);
    runTankerVersion(m, size, priority, capacity, 3,
                     best3, points3, litres3, calls3);
    cout << "\nPART 3: THE EMERGENCY TANKER\n";
    cout << "Tanker capacity Q = " << capacity << "\n";
    for (int i = 0; i < m; i++)
    {
        cout << "Request " << i + 1
             << ": " << size[i] << " litres, priority "
             << priority[i] << "\n";
    }
    cout << "\nBest group: ";
    printChosen(m, best2);
    cout << "\nBest litres = " << litres2;
    cout << "\nBest priority = " << points2 << "\n";
    cout << "\nCalls:\n";
    cout << "Version 1 = " << calls1 << "\n";
    cout << "Version 2 = " << calls2 << "\n";
    cout << "Version 3 = " << calls3 << "\n";
    if (sameGroup(m, best1, best2) &&
        sameGroup(m, best2, best3))
        cout << "SAME ANSWER IN ALL VERSIONS: YES\n";
    else
        cout << "SAME ANSWER IN ALL VERSIONS: NO\n";
    int smallSize[4], smallPriority[4];
    bool smallBest[4];
    int smallPoints, smallCalls;
    long long smallLitres, q4 = 0;
    for (int i = 0; i < 4; i++)
    {
        smallSize[i] = size[i];
        smallPriority[i] = priority[i];
        q4 += size[i];
    }
    q4 /= 2;
    runTankerVersion(4, smallSize, smallPriority, q4, 2,
                     smallBest, smallPoints,
                     smallLitres, smallCalls);
    cout << "\nSmall test:\n";
    cout << "Q4 = " << q4 << "\n";
    cout << "Best group: ";
    printChosen(4, smallBest);
    cout << "\nPriority = " << smallPoints;
    cout << "\nLitres = " << smallLitres;
    cout << "\nCalls = " << smallCalls << "\n";
    long long sig = calculateP3Signature(
        m, size, priority, best2, points2, litres2,
        calls1, calls2, calls3, q4, smallBest,
        smallPoints, smallLitres, smallCalls);
    cout << "\nP3 SIGNATURE = " << sig << "\n";
    return sig;
}

// ============================================================
// Part 4 - Map generation
// ============================================================
int myAbs(int x) { if (x < 0) return -x; return x; }

bool insideMap(int r, int c, int rows, int cols)
{
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

bool occupied(int r, int c, int well[][30], int rock[][30])
{
    return well[r][c] == 1 || rock[r][c] == 1;
}

void generateRawHeights(long long &state, int rows,
                        int cols, int h[][30])
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            h[i][j] = rnd(state, 0, 499);
}

void smoothOneRound(int rows, int cols,
                    int h[][30], int temp[][30])
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int sum = h[i][j], count = 1;
            if (insideMap(i - 1, j, rows, cols))
            { sum += h[i - 1][j]; count++; }
            if (insideMap(i, j + 1, rows, cols))
            { sum += h[i][j + 1]; count++; }
            if (insideMap(i + 1, j, rows, cols))
            { sum += h[i + 1][j]; count++; }
            if (insideMap(i, j - 1, rows, cols))
            { sum += h[i][j - 1]; count++; }
            temp[i][j] = sum / count;
        }
    }
}

void copyHeights(int rows, int cols, int h[][30], int temp[][30])
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            h[i][j] = temp[i][j];
}

void smoothMap(int rows, int cols, int rounds, int h[][30])
{
    int temp[30][30];
    for (int k = 0; k < rounds; k++)
    {
        smoothOneRound(rows, cols, h, temp);
        copyHeights(rows, cols, h, temp);
    }
}

void addValleyShape(int rows, int cols, int h[][30],
                    int centreR, int centreC)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            h[i][j] += 12 * (myAbs(i - centreR) +
                             myAbs(j - centreC));
}

void placeWells(long long &state, int rows, int cols,
                int count, int well[][30], int rock[][30])
{
    for (int k = 0; k < count; k++)
    {
        int r, c;
        do { r = rnd(state, 0, rows - 1); c = rnd(state, 0, cols - 1); }
        while (occupied(r, c, well, rock));
        well[r][c] = 1;
    }
}

void placeRocks(long long &state, int rows, int cols,
                int count, int well[][30], int rock[][30])
{
    for (int k = 0; k < count; k++)
    {
        int r, c;
        do { r = rnd(state, 0, rows - 1); c = rnd(state, 0, cols - 1); }
        while (occupied(r, c, well, rock));
        rock[r][c] = 1;
    }
}

void generateRain(int rows, int cols, int rain[][30],
                  int rock[][30], int sr, int sc, int P)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int amount = P - 6 * (myAbs(i - sr) + myAbs(j - sc));
            if (amount < 0 || rock[i][j] == 1) amount = 0;
            rain[i][j] = amount;
        }
    }
}

void buildMap(int id, int p[], int h[][30],
              int well[][30], int rock[][30],
              int rain[][30], int &cr, int &cc,
              int &sr, int &sc, int &P)
{
    int rows = p[5], cols = p[6];
    for (int i = 0; i < 30; i++)
        for (int j = 0; j < 30; j++)
        { well[i][j] = 0; rock[i][j] = 0; rain[i][j] = 0; }
    long long state;
    startPart(state, id, 4);
    generateRawHeights(state, rows, cols, h);
    smoothMap(rows, cols, p[7], h);
    cr = rnd(state, 0, rows - 1);
    cc = rnd(state, 0, cols - 1);
    addValleyShape(rows, cols, h, cr, cc);
    placeWells(state, rows, cols, p[9], well, rock);
    placeRocks(state, rows, cols, p[10], well, rock);
    sr = rnd(state, 0, rows - 1);
    sc = rnd(state, 0, cols - 1);
    P = rnd(state, 60, 120);
    generateRain(rows, cols, rain, rock, sr, sc, P);
}

void getDirectionOrder(int dir, int dr[], int dc[])
{
    int r[8][4] = {
        {-1,0,1,0},{0,1,0,-1},{1,0,-1,0},{0,-1,0,1},
        {0,-1,0,1},{-1,0,1,0},{0,-1,0,1},{1,0,-1,0}
    };
    int c[8][4] = {
        {0,1,0,-1},{1,0,-1,0},{0,-1,0,1},{-1,0,1,0},
        {1,0,-1,0},{0,-1,0,1},{-1,0,1,0},{0,1,0,-1}
    };
    for (int i = 0; i < 4; i++) { dr[i] = r[dir][i]; dc[i] = c[dir][i]; }
}

bool getNextCell(int r, int c, int rows, int cols,
                 int h[][30], int rock[][30],
                 int dr[], int dc[], int &nr, int &nc)
{
    int lowest = h[r][c];
    bool found = false;
    for (int k = 0; k < 4; k++)
    {
        int x = r + dr[k], y = c + dc[k];
        if (insideMap(x, y, rows, cols) && rock[x][y] == 0)
        {
            if (h[x][y] < lowest)
            { lowest = h[x][y]; nr = x; nc = y; found = true; }
        }
    }
    return found;
}

void findSinkNoMemory(int r, int c, int rows, int cols,
                      int h[][30], int well[][30], int rock[][30],
                      int dr[], int dc[],
                      int &sinkR, int &sinkC, long long &calls)
{
    calls++;
    if (well[r][c] == 1) { sinkR = r; sinkC = c; return; }
    int nr = -1, nc = -1;
    if (!getNextCell(r, c, rows, cols, h, rock, dr, dc, nr, nc))
    { sinkR = r; sinkC = c; return; }
    findSinkNoMemory(nr, nc, rows, cols, h, well, rock, dr, dc,
                     sinkR, sinkC, calls);
}

void findSinkMemory(int r, int c, int rows, int cols,
                    int h[][30], int well[][30], int rock[][30],
                    int dr[], int dc[],
                    int memoR[][30], int memoC[][30],
                    int &sinkR, int &sinkC, long long &calls)
{
    calls++;
    if (memoR[r][c] != -1) { sinkR = memoR[r][c]; sinkC = memoC[r][c]; return; }
    if (well[r][c] == 1) { memoR[r][c] = r; memoC[r][c] = c; }
    else
    {
        int nr = -1, nc = -1;
        if (!getNextCell(r, c, rows, cols, h, rock, dr, dc, nr, nc))
        { memoR[r][c] = r; memoC[r][c] = c; }
        else
        {
            int sr, sc;
            findSinkMemory(nr, nc, rows, cols, h, well, rock, dr, dc,
                           memoR, memoC, sr, sc, calls);
            memoR[r][c] = sr; memoC[r][c] = sc;
        }
    }
    sinkR = memoR[r][c]; sinkC = memoC[r][c];
}

void initialiseMemory(int rows, int cols,
                      int memoR[][30], int memoC[][30])
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
        { memoR[i][j] = -1; memoC[i][j] = -1; }
}

void calculateAllSinks(int rows, int cols,
                       int h[][30], int well[][30], int rock[][30],
                       int dr[], int dc[],
                       int memoR[][30], int memoC[][30],
                       long long &memoryCalls, long long &normalCalls)
{
    memoryCalls = 0; normalCalls = 0;
    initialiseMemory(rows, cols, memoR, memoC);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (rock[i][j] == 0)
            {
                int sr, sc;
                findSinkMemory(i, j, rows, cols, h, well, rock, dr, dc,
                               memoR, memoC, sr, sc, memoryCalls);
                findSinkNoMemory(i, j, rows, cols, h, well, rock, dr, dc,
                                 sr, sc, normalCalls);
            }
        }
    }
}

int findSinkIndex(int r, int c, int sinkR[], int sinkC[], int count)
{
    for (int i = 0; i < count; i++)
        if (sinkR[i] == r && sinkC[i] == c) return i;
    return -1;
}

void collectSinks(int rows, int cols, int rock[][30],
                  int memoR[][30], int memoC[][30],
                  int sinkR[], int sinkC[], int &count)
{
    count = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (rock[i][j] == 0)
            {
                if (findSinkIndex(memoR[i][j], memoC[i][j],
                                  sinkR, sinkC, count) == -1)
                {
                    sinkR[count] = memoR[i][j];
                    sinkC[count] = memoC[i][j];
                    count++;
                }
            }
        }
    }
}

void sortSinks(int h[][30], int sinkR[], int sinkC[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            int a = sinkR[i], b = sinkC[i];
            int x = sinkR[j], y = sinkC[j];
            bool change = false;
            if (h[x][y] < h[a][b]) change = true;
            else if (h[x][y] == h[a][b] && x < a) change = true;
            else if (h[x][y] == h[a][b] && x == a && y < b) change = true;
            if (change)
            {
                int t = sinkR[i]; sinkR[i] = sinkR[j]; sinkR[j] = t;
                t = sinkC[i]; sinkC[i] = sinkC[j]; sinkC[j] = t;
            }
        }
    }
}

char basinName(int index)
{
    if (index < 26) return char('A' + index);
    return char('a' + index - 26);
}

void buildBasinData(int rows, int cols, int rock[][30],
                    int rain[][30], int memoR[][30],
                    int memoC[][30], int sinkR[], int sinkC[],
                    int count, char basinMap[][30],
                    int basinCells[], long long basinWater[])
{
    for (int k = 0; k < count; k++)
    { basinCells[k] = 0; basinWater[k] = 0; }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (rock[i][j] == 1) basinMap[i][j] = '#';
            else
            {
                int k = findSinkIndex(memoR[i][j], memoC[i][j],
                                      sinkR, sinkC, count);
                basinMap[i][j] = basinName(k);
                basinCells[k]++;
                basinWater[k] += (long long)rain[i][j] * 200;
            }
        }
    }
}

char getFlowSymbol(int r, int c, int rows, int cols,
                   int h[][30], int well[][30], int rock[][30],
                   int memoR[][30], int memoC[][30],
                   int dr[], int dc[])
{
    if (rock[r][c] == 1) return '#';
    if (well[r][c] == 1) return 'W';
    if (memoR[r][c] == r && memoC[r][c] == c) return 'o';
    int nr = -1, nc = -1;
    if (!getNextCell(r, c, rows, cols, h, rock, dr, dc, nr, nc))
        return 'o';
    if (nr == r - 1) return '^';
    if (nc == c + 1) return '>';
    if (nr == r + 1) return 'v';
    return '<';
}

void printCharacterMap(int rows, int cols, char map[][30])
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << map[i][j] << " ";
        cout << endl;
    }
}

void addP4Signature(long long &sig, long long value)
{
    sig = (sig * 31 + value) % 1000000007;
}

void printHeightMap(int rows, int cols, int h[][30])
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << setw(4) << h[i][j];
        cout << endl;
    }
}

void printBasinTable(int count, int h[][30],
                     int sinkR[], int sinkC[],
                     int basinCells[], long long basinWater[],
                     int well[][30])
{
    cout << "\nBASIN TABLE\n";
    for (int k = 0; k < count; k++)
    {
        int r = sinkR[k], c = sinkC[k];
        cout << basinName(k) << " "
             << "(" << r << "," << c << ") "
             << "Height: " << h[r][c] << " ";
        if (well[r][c] == 1) cout << "WELL ";
        else cout << "NATURAL ";
        cout << "Cells: " << basinCells[k]
             << " Water: " << basinWater[k] << endl;
    }
}

long long calculateP4Signature(int rows, int cols,
                               int h[][30], char basinMap[][30],
                               int count, int sinkR[], int sinkC[],
                               int basinCells[], long long basinWater[],
                               long long memoryCalls,
                               long long normalCalls)
{
    long long sig = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            addP4Signature(sig, h[i][j]);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            addP4Signature(sig, (int)basinMap[i][j]);
    for (int k = 0; k < count; k++)
    {
        addP4Signature(sig, sinkR[k]);
        addP4Signature(sig, sinkC[k]);
        addP4Signature(sig, basinCells[k]);
        addP4Signature(sig, basinWater[k]);
    }
    addP4Signature(sig, memoryCalls);
    addP4Signature(sig, normalCalls);
    return sig;
}

void clearTestMapData(int rows, int cols,
                      int well[][30], int rock[][30], int rain[][30])
{
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
        { well[r][c] = 0; rock[r][c] = 0; rain[r][c] = 0; }
}

void processTestMap(int rows, int cols, int p[],
                    int h[][30], int well[][30],
                    int rock[][30], int rain[][30])
{
    int memoR[30][30], memoC[30][30];
    int sinkR[900], sinkC[900];
    int basinCells[900];
    long long basinWater[900];
    char basinMap[30][30], flowMap[30][30];
    int dr[4], dc[4];
    long long memoryCalls = 0, normalCalls = 0;
    int basinCount = 0;
    getDirectionOrder(p[8], dr, dc);
    calculateAllSinks(rows, cols, h, well, rock, dr, dc,
                      memoR, memoC, memoryCalls, normalCalls);
    collectSinks(rows, cols, rock, memoR, memoC,
                 sinkR, sinkC, basinCount);
    sortSinks(h, sinkR, sinkC, basinCount);
    buildBasinData(rows, cols, rock, rain, memoR, memoC,
                   sinkR, sinkC, basinCount, basinMap,
                   basinCells, basinWater);
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            flowMap[r][c] = getFlowSymbol(r, c, rows, cols, h,
                                          well, rock, memoR, memoC,
                                          dr, dc);
    cout << "\nTESTMAP FLOW MAP\n";
    printCharacterMap(rows, cols, flowMap);
    cout << "\nTESTMAP BASIN MAP\n";
    printCharacterMap(rows, cols, basinMap);
    printBasinTable(basinCount, h, sinkR, sinkC,
                    basinCells, basinWater, well);
    cout << "\nMemory calls: " << memoryCalls << endl;
    cout << "Normal calls: " << normalCalls << endl;
}

void runTestMap(int rows, int cols, int p[])
{
    int h[30][30];
    int well[30][30], rock[30][30], rain[30][30];
    if (rows < 1 || rows > 30 || cols < 1 || cols > 30)
    { cout << "ERROR: bad number" << endl; return; }
    clearTestMapData(rows, cols, well, rock, rain);
    cout << "Enter " << rows << " rows of "
         << cols << " heights:" << endl;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            cin >> h[r][c];
    char leftover[101];
    cin.getline(leftover, 101);
    processTestMap(rows, cols, p, h, well, rock, rain);
}

long long displayPart4(int id, int p[], BasinStore &store)
{
    int h[30][30], well[30][30], rock[30][30], rain[30][30];
    int memoR[30][30], memoC[30][30];
    int sinkR[900], sinkC[900];
    int basinCells[900];
    long long basinWater[900];
    char basinMap[30][30], flowMap[30][30];
    int cr, cc, sr, sc, P;
    int dr[4], dc[4];
    int rows = p[5], cols = p[6];
    long long memoryCalls, normalCalls;
    buildMap(id, p, h, well, rock, rain, cr, cc, sr, sc, P);
    getDirectionOrder(p[8], dr, dc);
    calculateAllSinks(rows, cols, h, well, rock, dr, dc,
                      memoR, memoC, memoryCalls, normalCalls);
    int count;
    collectSinks(rows, cols, rock, memoR, memoC,
                 sinkR, sinkC, count);
    sortSinks(h, sinkR, sinkC, count);
    buildBasinData(rows, cols, rock, rain, memoR, memoC,
                   sinkR, sinkC, count, basinMap,
                   basinCells, basinWater);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            flowMap[i][j] = getFlowSymbol(i, j, rows, cols, h,
                                          well, rock, memoR, memoC,
                                          dr, dc);
    cout << "\nHEIGHT MAP\n";
    printHeightMap(rows, cols, h);
    cout << "\nFLOW MAP\n";
    printCharacterMap(rows, cols, flowMap);
    cout << "\nBASIN MAP\n";
    printCharacterMap(rows, cols, basinMap);
    printBasinTable(count, h, sinkR, sinkC,
                    basinCells, basinWater, well);
    cout << "\nMemory calls: " << memoryCalls << endl;
    cout << "Normal calls: " << normalCalls << endl;

    store.rows = rows;
    store.cols = cols;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            store.map[i][j] = basinMap[i][j];
    store.count = count;
    for (int i = 0; i < count; i++)
        store.water[i] = basinWater[i];

    long long signature = calculateP4Signature(
        rows, cols, h, basinMap, count,
        sinkR, sinkC, basinCells, basinWater,
        memoryCalls, normalCalls);
    cout << "P4 signature: " << signature << endl;
    return signature;
}

// ============================================================
// Part 5 - Pipes
// ============================================================
bool hasPipe(int A[][10], int u, int v) { return A[u][v] == 1; }

void generatePipes(long long &state, int id, int nr,
                   int A[][10], int pipeU[], int pipeV[],
                   int &pipeCount)
{
    int u, v;
    pipeCount = 0;
    for (u = 0; u < nr; u++)
        for (v = 0; v < nr; v++)
            A[u][v] = 0;
    for (u = 0; u < nr; u++)
    {
        for (v = u + 1; v < nr; v++)
        {
            if (rnd(state, 1, 100) <= 40)
            {
                A[u][v] = 1; A[v][u] = 1;
                pipeU[pipeCount] = u;
                pipeV[pipeCount] = v;
                pipeCount++;
            }
        }
    }
    for (v = 1; v < nr; v++)
    {
        bool connected = false;
        for (u = 0; u < v; u++)
            if (A[u][v] == 1) connected = true;
        if (!connected)
        {
            A[v - 1][v] = 1; A[v][v - 1] = 1;
            pipeU[pipeCount] = v - 1;
            pipeV[pipeCount] = v;
            pipeCount++;
        }
    }
}

void sortPipes(int pipeU[], int pipeV[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (pipeU[i] > pipeU[j] ||
                (pipeU[i] == pipeU[j] && pipeV[i] > pipeV[j]))
            {
                int t = pipeU[i]; pipeU[i] = pipeU[j]; pipeU[j] = t;
                t = pipeV[i]; pipeV[i] = pipeV[j]; pipeV[j] = t;
            }
        }
    }
}

void calculateDegrees(int nr, int A[][10], int degree[])
{
    for (int i = 0; i < nr; i++)
    {
        degree[i] = 0;
        for (int j = 0; j < nr; j++)
            degree[i] += A[i][j] * A[j][i];
    }
}

void displayPipeNetwork(int nr, int A[][10],
                        int pipeU[], int pipeV[],
                        int pipeCount, int degree[])
{
    cout << "\nPIPE LIST\n";
    for (int i = 0; i < pipeCount; i++)
        cout << char('A' + pipeU[i]) << char('A' + pipeV[i]) << " ";
    cout << "\nTotal pipes: " << pipeCount << "\n";
    cout << "\nADJACENCY MATRIX A\n";
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) cout << A[i][j] << " ";
        cout << endl;
    }
    cout << "\nDIAGONAL OF A SQUARED\n";
    for (int i = 0; i < nr; i++) cout << degree[i] << " ";
    cout << "\n\nRESERVOIR DEGREES\n";
    for (int i = 0; i < nr; i++)
        cout << char('A' + i) << ": " << degree[i] << endl;
}

void displayPart5Stage2(int id, int p[])
{
    int nr = p[11];
    int A[10][10];
    int pipeU[50], pipeV[50], pipeCount, degree[10];
    long long state;
    startPart(state, id, 5);
    generatePipes(state, id, nr, A, pipeU, pipeV, pipeCount);
    sortPipes(pipeU, pipeV, pipeCount);
    calculateDegrees(nr, A, degree);
    cout << "\n========== PART 5: PIPE NETWORK ==========\n";
    displayPipeNetwork(nr, A, pipeU, pipeV, pipeCount, degree);
}

void multiplyMatrices(int n, int A[][10], int B[][10],
                      int C[][10], long long &count)
{
    const long long MOD = 1000003;
    int i, j, k;
    long long sum, term;
    count++;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            sum = 0;
            for (k = 0; k < n; k++)
            {
                term = ((long long)A[i][k] * B[k][j]) % MOD;
                sum = (sum + term) % MOD;
            }
            C[i][j] = (int)sum;
        }
    }
}

void copyMatrix(int n, int source[][10], int destination[][10])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            destination[i][j] = source[i][j];
}

void matrixPower(int A[][10], int k, int n,
                 int result[][10], long long &count)
{
    int half[10][10], squared[10][10];
    if (k == 1) { copyMatrix(n, A, result); return; }
    matrixPower(A, k / 2, n, half, count);
    multiplyMatrices(n, half, half, squared, count);
    if (k % 2 == 1) multiplyMatrices(n, squared, A, result, count);
    else copyMatrix(n, squared, result);
}

void displayMatrix(int n, int A[][10])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++) cout << A[i][j] << " ";
        cout << endl;
    }
}

bool matricesEqual(int n, int A[][10], int B[][10])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (A[i][j] != B[i][j]) return false;
    return true;
}

void displayPart5Stage3(int id, int p[])
{
    int nr = p[11];
    int K = p[12];
    int A[10][10];
    int pipeU[50], pipeV[50], pipeCount;
    int W1[10][10], W2[10][10], temp[10][10];
    long long state, count1 = 0, count2 = 0;
    startPart(state, id, 5);
    generatePipes(state, id, nr, A, pipeU, pipeV, pipeCount);
    copyMatrix(nr, A, W1);
    for (int step = 1; step < K; step++)
    {
        multiplyMatrices(nr, W1, A, temp, count1);
        copyMatrix(nr, temp, W1);
    }
    matrixPower(A, K, nr, W2, count2);
    cout << "\n========== PART 5: MATRIX POWER ==========\n";
    cout << "\nMETHOD 1: REPEATED MULTIPLICATION\n";
    displayMatrix(nr, W1);
    cout << "Matrix multiplications: " << count1 << endl;
    cout << "\nMETHOD 2: RECURSIVE EXPONENTIATION\n";
    displayMatrix(nr, W2);
    cout << "Matrix multiplications: " << count2 << endl;
    cout << "\nCOMPARISON\n";
    if (matricesEqual(nr, W1, W2))
        cout << "Both methods produce the same matrix.\n";
    else
        cout << "ERROR: matrices do not match.\n";
}

long long calculateDeterminant(int M[][10], int s, long long &calls)
{
    int minor[10][10];
    long long answer = 0, value;
    calls++;
    if (s == 1) return M[0][0];
    for (int col = 0; col < s; col++)
    {
        int r2 = 0;
        for (int r = 1; r < s; r++)
        {
            int c2 = 0;
            for (int c = 0; c < s; c++)
            {
                if (c != col) { minor[r2][c2] = M[r][c]; c2++; }
            }
            r2++;
        }
        value = calculateDeterminant(minor, s - 1, calls);
        if (col % 2 == 0) answer += (long long)M[0][col] * value;
        else answer -= (long long)M[0][col] * value;
    }
    return answer;
}

void buildCofactor(int nr, int A[][10], int L[][10])
{
    int degree;
    for (int i = 0; i < nr - 1; i++)
    {
        degree = 0;
        for (int j = 0; j < nr; j++) degree += A[i][j];
        for (int j = 0; j < nr - 1; j++)
        {
            if (i == j) L[i][j] = degree;
            else if (A[i][j] == 1) L[i][j] = -1;
            else L[i][j] = 0;
        }
    }
}

void visitReservoir(int current, int pipeU[], int pipeV[],
                    int selected[], int chosen,
                    int visited[], int &visitedCount)
{
    for (int i = 0; i < chosen; i++)
    {
        int u = pipeU[selected[i]];
        int v = pipeV[selected[i]];
        int next = -1;
        if (u == current) next = v;
        else if (v == current) next = u;
        if (next != -1 && visited[next] == 0)
        {
            visited[next] = 1;
            visitedCount++;
            visitReservoir(next, pipeU, pipeV, selected, chosen,
                           visited, visitedCount);
        }
    }
}

bool isConnectedGroup(int nr, int pipeU[], int pipeV[],
                      int selected[], int chosen)
{
    int visited[10] = {0};
    int visitedCount = 1;
    visited[0] = 1;
    visitReservoir(0, pipeU, pipeV, selected, chosen,
                   visited, visitedCount);
    return visitedCount == nr;
}

void enumerateGroups(int start, int chosen, int needed,
                     int pipeCount, int nr,
                     int pipeU[], int pipeV[], int selected[],
                     long long &groupsChecked, long long &plansFound)
{
    if (chosen == needed)
    {
        groupsChecked++;
        if (isConnectedGroup(nr, pipeU, pipeV, selected, chosen))
            plansFound++;
        return;
    }
    for (int i = start; i <= pipeCount - (needed - chosen); i++)
    {
        selected[chosen] = i;
        enumerateGroups(i + 1, chosen + 1, needed, pipeCount, nr,
                        pipeU, pipeV, selected,
                        groupsChecked, plansFound);
    }
}

void displayPart5Stage4(int id, int p[])
{
    int nr = p[11];
    int A[10][10];
    int pipeU[50], pipeV[50];
    int L[10][10], selected[10];
    int pipeCount;
    long long state;
    long long detCalls = 0, groupsChecked = 0, plansFound = 0, plansDet;
    startPart(state, id, 5);
    generatePipes(state, id, nr, A, pipeU, pipeV, pipeCount);
    sortPipes(pipeU, pipeV, pipeCount);
    buildCofactor(nr, A, L);
    plansDet = calculateDeterminant(L, nr - 1, detCalls);
    enumerateGroups(0, 0, nr - 1, pipeCount, nr,
                    pipeU, pipeV, selected,
                    groupsChecked, plansFound);
    cout << "\n========== PART 5: SPANNING TREES ==========\n";
    cout << "\nMETHOD 1: KIRCHHOFF'S THEOREM\n";
    cout << "Number of plans: " << plansDet << endl;
    cout << "Determinant calls: " << detCalls << endl;
    cout << "\nMETHOD 2: RECURSIVE ENUMERATION\n";
    cout << "Groups checked: " << groupsChecked << endl;
    cout << "Plans found: " << plansFound << endl;
    cout << "\nCOMPARISON\n";
    if (plansDet == plansFound)
        cout << "Both methods produce the same answer.\n";
    else
        cout << "ERROR: plans do not match.\n";
}

void runTestPipes(int nr, int m)
{
    int A[10][10] = {0};
    int pipeU[50], pipeV[50];
    int L[10][10], selected[10];
    char first, second;
    int u, v;
    long long detCalls = 0, groupsChecked = 0, plansFound = 0, plansDet;
    if (nr < 2 || nr > 10 || m < 0 || m > 45)
    { cout << "ERROR: bad number\n"; return; }
    for (int i = 0; i < m; i++)
    {
        cin >> first >> second;
        if (first >= 'a' && first <= 'z') first = first - 'a' + 'A';
        if (second >= 'a' && second <= 'z') second = second - 'a' + 'A';
        u = first - 'A'; v = second - 'A';
        if (u < 0 || u >= nr || v < 0 || v >= nr || u == v)
        { cout << "ERROR: bad number\n"; return; }
        if (A[u][v] == 0)
        { A[u][v] = 1; A[v][u] = 1; pipeU[i] = u; pipeV[i] = v; }
        else { cout << "ERROR: duplicate pipe\n"; return; }
    }
    sortPipes(pipeU, pipeV, m);
    buildCofactor(nr, A, L);
    plansDet = calculateDeterminant(L, nr - 1, detCalls);
    enumerateGroups(0, 0, nr - 1, m, nr,
                    pipeU, pipeV, selected,
                    groupsChecked, plansFound);
    cout << "\n========== TESTPIPES RESULT ==========\n";
    cout << "Reservoirs: " << nr << endl;
    cout << "Pipes: " << m << endl;
    cout << "\nMETHOD 1: KIRCHHOFF'S THEOREM\n";
    cout << "Number of plans: " << plansDet << endl;
    cout << "Determinant calls: " << detCalls << endl;
    cout << "\nMETHOD 2: RECURSIVE ENUMERATION\n";
    cout << "Groups checked: " << groupsChecked << endl;
    cout << "Plans found: " << plansFound << endl;
    cout << "\nCOMPARISON\n";
    if (plansDet == plansFound)
        cout << "Both methods produce the same answer.\n";
    else
        cout << "ERROR: plans do not match.\n";
}

void askForTestPipes()
{
    int nr, m;
    cout << "\nEnter reservoirs and pipes: ";
    cin >> nr >> m;
    runTestPipes(nr, m);
}

void askForTestMap(int p[])
{
    int rows, cols;
    cout << "\nEnter test map dimensions (rows cols): ";
    cin >> rows >> cols;
    runTestMap(rows, cols, p);
}

long long calculateP5Signature(int nr, int pipeCount,
                               int pipeU[], int pipeV[],
                               int W[][10],
                               long long mult1, long long mult2,
                               long long plansDet, long long detCalls,
                               long long groupsChecked, long long plansFound)
{
    long long signature = 0;
    addSignature(signature, nr);
    addSignature(signature, pipeCount);
    for (int i = 0; i < pipeCount; i++)
    { addSignature(signature, pipeU[i]); addSignature(signature, pipeV[i]); }
    for (int i = 0; i < nr; i++)
        for (int j = 0; j < nr; j++)
            addSignature(signature, W[i][j]);
    addSignature(signature, mult1);
    addSignature(signature, mult2);
    addSignature(signature, plansDet);
    addSignature(signature, detCalls);
    addSignature(signature, groupsChecked);
    addSignature(signature, plansFound);
    return signature;
}

long long displayPart5Signature(int id, int p[])
{
    int nr = p[11];
    int K = p[12];
    int A[10][10];
    int pipeU[50], pipeV[50];
    int L[10][10], selected[10];
    int W1[10][10], W2[10][10], temp[10][10];
    int pipeCount;
    long long state;
    long long mult1 = 0, mult2 = 0;
    long long detCalls = 0, groupsChecked = 0;
    long long plansFound = 0, plansDet, signature;
    startPart(state, id, 5);
    generatePipes(state, id, nr, A, pipeU, pipeV, pipeCount);
    sortPipes(pipeU, pipeV, pipeCount);
    copyMatrix(nr, A, W1);
    for (int i = 1; i < K; i++)
    {
        multiplyMatrices(nr, W1, A, temp, mult1);
        copyMatrix(nr, temp, W1);
    }
    matrixPower(A, K, nr, W2, mult2);
    buildCofactor(nr, A, L);
    plansDet = calculateDeterminant(L, nr - 1, detCalls);
    enumerateGroups(0, 0, nr - 1, pipeCount, nr,
                    pipeU, pipeV, selected,
                    groupsChecked, plansFound);
    cout << "\n========== PART 5 FINAL SIGNATURE ==========\n";
    if (!matricesEqual(nr, W1, W2) || plansDet != plansFound)
    { cout << "ERROR: Part 5 verification failed.\n"; return 0; }
    signature = calculateP5Signature(
        nr, pipeCount, pipeU, pipeV, W1,
        mult1, mult2, plansDet,
        detCalls, groupsChecked, plansFound);
    cout << "All Part 5 calculations verified.\n";
    cout << "P5 signature: " << signature << endl;
    return signature;
}

// ============================================================
// Part 6 - Find, SMS, Basin Supply
// ============================================================
void findMohalla(char searchCode[], int n,
                 char codes[][7], char type[],
                 int size[], int row[], int col[],
                 long long demand[])
{
    char target[101], current[101];
    int comparisons = 0;
    myCopy(target, searchCode);
    toUpperCase(target);
    for (int i = 0; i < n; i++)
    {
        myCopy(current, codes[i]);
        toUpperCase(current);
        comparisons++;
        if (myCompare(target, current) == 0)
        {
            cout << "\nMOHALLA FOUND\n";
            cout << "Mohalla Number: " << i + 1 << "\n";
            cout << "Code: " << codes[i] << "\n";
            cout << "Type: " << type[i] << "\n";
            cout << "Size: " << size[i] << "\n";
            cout << "Row: " << row[i] << "\n";
            cout << "Column: " << col[i] << "\n";
            cout << "Demand: " << demand[i] << " litres\n";
            cout << "Comparisons: " << comparisons << "\n";
            return;
        }
    }
    cout << "\nMOHALLA NOT FOUND\n";
    cout << "Comparisons: " << comparisons << "\n";
}

void appendChar(char report[], int &length, char ch)
{
    report[length] = ch;
    length++;
    report[length] = '\0';
}

void appendCount(char report[], int &length, int count)
{
    if (count > 1)
    {
        if (count >= 10) appendChar(report, length, '0' + count / 10);
        appendChar(report, length, '0' + count % 10);
    }
}

void makeSMSReport(int id, int rows, int cols,
                   char basinMap[][30], char report[],
                   int &length, long long &hash)
{
    length = 0;
    report[0] = '\0';
    appendChar(report, length, 'K');
    appendChar(report, length, 'A');
    appendChar(report, length, 'R');
    appendChar(report, length, 'E');
    appendChar(report, length, 'Z');
    int digits[6];
    int number = id;
    for (int i = 5; i >= 0; i--)
    { digits[i] = number % 10; number = number / 10; }
    for (int i = 0; i < 6; i++)
        appendChar(report, length, '0' + digits[i]);
    appendChar(report, length, ':');
    for (int i = 0; i < rows; i++)
    {
        int j = 0;
        while (j < cols)
        {
            int count = 1;
            while (j + count < cols &&
                   basinMap[i][j] == basinMap[i][j + count])
                count++;
            appendCount(report, length, count);
            appendChar(report, length, basinMap[i][j]);
            j = j + count;
        }
        if (i < rows - 1) appendChar(report, length, '/');
    }
    hash = 0;
    for (int i = 0; i < length; i++)
        hash = (hash * 131 + report[i]) % 1000000007;
}

int decodeSMSReport(char report[], char decoded[][30],
                    int expectedRows, int expectedCols)
{
    int i = 0;
    while (report[i] != '\0' && report[i] != ':') i++;
    if (report[i] != ':') return 0;
    i++;
    int r = 0, c = 0;
    while (report[i] != '\0')
    {
        if (report[i] == '/')
        {
            if (c != expectedCols) return 0;
            r++; c = 0; i++; continue;
        }
        int count = 0;
        while (report[i] >= '0' && report[i] <= '9')
        { count = count * 10 + report[i] - '0'; i++; }
        if (count == 0) count = 1;
        char value = report[i];
        if (value == '\0' || value == '/') return 0;
        for (int j = 0; j < count; j++)
        {
            if (r >= expectedRows || c >= expectedCols) return 0;
            decoded[r][c] = value;
            c++;
        }
        i++;
    }
    return (r == expectedRows - 1 && c == expectedCols);
}

void displaySMSReport(int id, BasinStore &store)
{
    char report[2000];
    char decoded[30][30];
    int length, smsNeeded, correct;
    long long hash;
    makeSMSReport(id, store.rows, store.cols,
                  store.map, report, length, hash);
    smsNeeded = (length + 159) / 160;
    correct = decodeSMSReport(report, decoded, store.rows, store.cols);
    if (correct)
    {
        for (int i = 0; i < store.rows; i++)
            for (int j = 0; j < store.cols; j++)
                if (decoded[i][j] != store.map[i][j]) correct = 0;
    }
    cout << "\n========== SMS REPORT ==========\n";
    cout << "Report: " << report << "\n";
    cout << "Length: " << length << "\n";
    cout << "SMS needed: " << smsNeeded << "\n";
    cout << "Hash: " << hash << "\n";
    if (correct) cout << "ROUND TRIP: OK\n";
    else cout << "ROUND TRIP: FAILED\n";
}

void assignMohallaBasins(int n, int row[], int col[],
                         char basin[], int cellR[], int cellC[],
                         BasinStore &store)
{
    for (int i = 0; i < n; i++)
    {
        cellR[i] = row[i] * store.rows / 100;
        cellC[i] = col[i] * store.cols / 100;
        basin[i] = store.map[cellR[i]][cellC[i]];
    }
}

void distributeBasinWater(int n, char basin[],
                          long long demand[], long long received[],
                          long long &delivered, long long &waterLeft,
                          int &cutOff, BasinStore &store)
{
    delivered = 0; waterLeft = 0; cutOff = 0;
    for (int i = 0; i < n; i++)
    {
        received[i] = 0;
        if (basin[i] == '#') cutOff++;
    }
    for (int b = 0; b < store.count; b++)
    {
        int localCount = 0;
        int localIndex[20];
        long long localDemand[20], localAllocation[20];
        long long total = 0;
        for (int i = 0; i < n; i++)
        {
            if (basin[i] == 'A' + b)
            {
                localIndex[localCount] = i;
                localDemand[localCount] = demand[i];
                total += demand[i];
                localCount++;
            }
        }
        if (total <= store.water[b])
        {
            for (int i = 0; i < localCount; i++)
                localAllocation[i] = localDemand[i];
        }
        else if (localCount > 0 && total > 0)
        {
            policyB(localCount, localDemand, localAllocation,
                    store.water[b], total);
        }
        long long basinUsed = 0;
        for (int i = 0; i < localCount; i++)
        {
            received[localIndex[i]] = localAllocation[i];
            basinUsed += localAllocation[i];
        }
        delivered += basinUsed;
        waterLeft += store.water[b] - basinUsed;
    }
}

void displayBasinSupply(int n, char codes[][7],
                        int row[], int col[],
                        long long demand[], BasinStore &store)
{
    char basin[20];
    int cellR[20], cellC[20];
    long long received[20];
    long long delivered, waterLeft;
    int cutOff;
    assignMohallaBasins(n, row, col, basin, cellR, cellC, store);
    distributeBasinWater(n, basin, demand, received,
                         delivered, waterLeft, cutOff, store);
    cout << "\n========== BASIN WATER SUPPLY ==========\n";
    cout << left << setw(8) << "No."
         << setw(12) << "Code"
         << setw(9) << "Basin"
         << setw(14) << "Demand"
         << setw(14) << "Received"
         << "Percent\n";
    for (int i = 0; i < n; i++)
    {
        int percent = 0;
        if (demand[i] > 0) percent = (int)(received[i] * 100 / demand[i]);
        cout << left << setw(8) << i + 1
             << setw(12) << codes[i]
             << setw(9) << basin[i]
             << setw(14) << demand[i]
             << setw(14) << received[i]
             << percent << "%\n";
    }
    cout << "\nLitres delivered: " << delivered << "\n";
    cout << "Mohallas cut off: " << cutOff << "\n";
    cout << "Water left: " << waterLeft << "\n";
}

long long calculateP6Signature(int id, int n,
                               int row[], int col[],
                               long long demand[], BasinStore &store)
{
    char basin[20];
    int cellR[20], cellC[20];
    long long received[20];
    long long delivered, waterLeft;
    int cutOff;
    char report[2000];
    int length;
    long long hash, signature = 0;
    makeSMSReport(id, store.rows, store.cols,
                  store.map, report, length, hash);
    addSignature(signature, length);
    addSignature(signature, (length + 159) / 160);
    addSignature(signature, hash);
    assignMohallaBasins(n, row, col, basin, cellR, cellC, store);
    distributeBasinWater(n, basin, demand, received,
                         delivered, waterLeft, cutOff, store);
    for (int i = 0; i < n; i++)
    {
        addSignature(signature, basin[i]);
        addSignature(signature, received[i]);
    }
    addSignature(signature, delivered);
    addSignature(signature, waterLeft);
    return signature;
}

long long displayP6Signature(int id, int n,
                             int row[], int col[],
                             long long demand[], BasinStore &store)
{
    long long signature;
    signature = calculateP6Signature(id, n, row, col, demand, store);
    cout << "P6 Signature=" << signature << "\n";
    return signature;
}

// ============================================================
// FINAL signature - combines P0..P6
// ============================================================
long long calculateFinalSignature(long long p0, long long p1,
                                  long long p2, long long p3,
                                  long long p4, long long p5,
                                  long long p6)
{
    long long finalSig = 0;
    addSignature(finalSig, p0);
    addSignature(finalSig, p1);
    addSignature(finalSig, p2);
    addSignature(finalSig, p3);
    addSignature(finalSig, p4);
    addSignature(finalSig, p5);
    addSignature(finalSig, p6);
    return finalSig;
}

// ============================================================
// Command handlers
// ============================================================
struct AppState
{
    int id;
    int p[13];
    char type[20];
    int size[20];
    char codes[20][7];
    int row[20], col[20];
    long long demand[20];
    long long total;
    int idSet;
    BasinStore store;
    long long p0, p1, p2, p3, p4, p5, p6; // Storage for signatures
};

void doSIGN(AppState &st);

void doSetID(AppState &st, char second[])
{
    int valid;
    st.id = textToNumber(second, valid);
    if (!valid) { displayError(3); return; }
    if (!isValidID(st.id)) { displayError(4); return; }
    prepareID(st.id, st.p);
    generateMohallas(st.id, st.p, st.type, st.size, st.codes,
                     st.row, st.col, st.demand);
    st.total = calculateTotalDemand(st.p[0], st.demand);
    st.idSet = 1;
    st.p0 = calculateP0Signature(st.p);
    displayPart0(st.id);
}

void doALL(AppState &st)
{
    displayPart0(st.id);
    
    printPeople(st.p[0], st.type, st.size, st.codes, st.row, st.col,
                st.demand, st.total);
    st.p1 = calculateP1Signature(st.p[0], st.type, st.size, st.codes,
                                 st.row, st.col, st.demand, st.total);

    st.p2 = displayPart2(st.id, st.p, st.type, st.demand, st.total);
    st.p3 = displayPart3(st.id, st.p);
    st.p4 = displayPart4(st.id, st.p, st.store);
    
    displayPart5Stage2(st.id, st.p);
    displayPart5Stage3(st.id, st.p);
    displayPart5Stage4(st.id, st.p);
    st.p5 = displayPart5Signature(st.id, st.p);
    
    displaySMSReport(st.id, st.store);
    displayBasinSupply(st.p[0], st.codes, st.row, st.col,
                       st.demand, st.store);
    st.p6 = displayP6Signature(st.id, st.p[0], st.row, st.col,
                               st.demand, st.store);
    
    cout << "\n";
    doSIGN(st);
}

void doSIGN(AppState &st)
{
    if (st.p1 == 0) {
        st.p1 = calculateP1Signature(st.p[0], st.type, st.size, st.codes,
                                     st.row, st.col, st.demand, st.total);
    }
    
    if (st.p2 == 0) st.p2 = displayPart2(st.id, st.p, st.type, st.demand, st.total);
    if (st.p3 == 0) st.p3 = displayPart3(st.id, st.p);
    if (st.p4 == 0) st.p4 = displayPart4(st.id, st.p, st.store);
    if (st.p5 == 0) st.p5 = displayPart5Signature(st.id, st.p);
    if (st.p6 == 0) {
        displaySMSReport(st.id, st.store);
        displayBasinSupply(st.p[0], st.codes, st.row, st.col, st.demand, st.store);
        st.p6 = displayP6Signature(st.id, st.p[0], st.row, st.col, st.demand, st.store);
    }

    cout << "\n========== ALL SIGNATURES ==========\n";
    cout << "P0 = " << st.p0 << "\n";
    cout << "P1 = " << st.p1 << "\n";
    cout << "P2 = " << st.p2 << "\n";
    cout << "P3 = " << st.p3 << "\n";
    cout << "P4 = " << st.p4 << "\n";
    cout << "P5 = " << st.p5 << "\n";
    cout << "P6 = " << st.p6 << "\n";

    long long finalSig = calculateFinalSignature(st.p0, st.p1, st.p2, st.p3,
                                                 st.p4, st.p5, st.p6);
    cout << "FINAL = " << finalSig << "\n";
}

void dispatchCommand(AppState &st, int cmd, char second[])
{
    switch (cmd)
    {
        case 2: displayPart0(st.id); break;
        case 3: printPeople(st.p[0], st.type, st.size, st.codes,
                            st.row, st.col, st.demand, st.total); break;
        case 4: st.p2 = displayPart2(st.id, st.p, st.type, st.demand, st.total); break;
        case 5: st.p3 = displayPart3(st.id, st.p); break;
        case 6: st.p4 = displayPart4(st.id, st.p, st.store); break;
        case 7:
            displayPart5Stage2(st.id, st.p);
            displayPart5Stage3(st.id, st.p);
            displayPart5Stage4(st.id, st.p);
            st.p5 = displayPart5Signature(st.id, st.p);
            break;
        case 8:
            st.p4 = displayPart4(st.id, st.p, st.store);
            displaySMSReport(st.id, st.store);
            displayBasinSupply(st.p[0], st.codes, st.row, st.col,
                               st.demand, st.store);
            st.p6 = displayP6Signature(st.id, st.p[0], st.row, st.col,
                               st.demand, st.store);
            break;
        case 9:
            if (second[0] == '\0') { displayError(2); break; }
            findMohalla(second, st.p[0], st.codes, st.type,
                        st.size, st.row, st.col, st.demand);
            break;
        case 10: askForTestMap(st.p); break;
        case 11: askForTestPipes(); break;
        case 12: doALL(st); break;
        case 13: doSIGN(st); break;
        default: displayError(1); break;
    }
}

int main()
{
    AppState st;
    st.id = 618266;
    st.idSet = 0;
    st.p0 = st.p1 = st.p2 = st.p3 = st.p4 = st.p5 = st.p6 = 0;

    char line[101], command[101], second[101], third[101];

    while (true)
    {
        if (!cin.getline(line, 101)) break;
        cout << ">> " << line << "\n";
        splitCommand(line, command, second, third);
        toUpperCase(command);
        if (command[0] == '\0') continue;

        int cmd = getCommandNumber(command);

        if (cmd == 15) return 0;
        if (cmd == 14) { displayHelp(); continue; }
        if (cmd == 1)
        {
            if (second[0] == '\0') { displayError(2); continue; }
            doSetID(st, second); continue;
        }
        if (cmd == 0) { displayError(1); continue; }
        if (!st.idSet) { displayError(5); continue; }

        dispatchCommand(st, cmd, second);
    }
    return 0;
}
