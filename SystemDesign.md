# Aasra – Complete System Design and Three-Member Development Plan

I have reviewed both uploaded sources, including the complete project explanation and both pages of the PDF proposal.

The most important conclusion is that you should build one integrated C++ application, not three separate programs. Each member will develop an independent module, but all three modules must follow the same class definitions, data structures, naming conventions and function interfaces.

Before defining the design, there is one important distinction between your two documents.

## 1. What the two sources establish

Source 1: Project Proposal – Aasra

Original project scope

The proposal establishes:

- Parametric agricultural insurance for wheat farmers.
- Three districts: Bahawalnagar, Bahawalpur and Rahim Yar Khan.
- Two weather risks: drought and excessive heat.
- Historical rainfall and temperature data.
- Premium calculation using historical risk.
- Automatic payout calculation when predefined weather conditions are met.
- Reports on premiums, payouts and overall risk.

It explicitly requires six OOP concepts and the DSA topics of arrays, linked lists, stacks, queues, maps, sorting, searching, trees, recursion and Big O analysis.&#x20;

Project_Proposal.pdf



Source 2: Project Explanation – Kisaan Aasra

Detailed implementation guide

This expands the proposal into a C++ console application with:

- Farmer and agricultural risk profiling.
- Insurance policies and premium calculations.
- Weather intelligence and trigger detection.
- Payout and financial analytics.
- CSV-based data storage.
- Historical back-testing.
- Basis-risk analysis.
- Policy comparison simulation.

It proposes four modules for four members, detailed class responsibilities and a suggested folder structure.&#x20;

Project-Explanation.txt



### Important decisions before coding

There are four things we need to standardise.

| Issue             | Decision                                                                                                                   |
| ----------------- | -------------------------------------------------------------------------------------------------------------------------- |
| Project name      | Use Aasra as the formal name from the proposal; Kisaan Aasra can remain the extended product name if your team prefers it. |
| Number of members | Convert the explanation's four-module architecture into three integrated modules.                                          |
| Application type  | C++ console-based academic prototype.                                                                                      |
| Insurance scope   | Wheat, three districts, drought and excessive heat; no real insurance transactions or actual financial transfers.          |

The detailed guide also discusses ERA5-Land, CHIRPS and potential PMD data, alongside district-level wheat yield information. These are proposed data sources, not confirmation that every required dataset is already available.&#x20;

Project-Explanation.txt



## 2. Recommended system design

### 2.1 Overall architecture

Your application should have five logical layers:

1\. Presentation layer

Console menu, user input and displayed reports

`ApplicationController`

2\. Business logic layer

Farmer & Policy

Member 1

Weather & Risk

Member 2

Payout & Reports

Member 3

3\. Shared model layer

Common structures, enumerations, dates, weather indicators and results

`ProjectTypes.h`

4\. Data access layer

CSV reading, writing, validation and repositories

`FileHandler`

5\. Storage layer

Weather, yield, crop calendar, farmers, policies, payouts and transactions CSV files

The main principle is that each layer has a separate responsibility.

For example, `main.cpp` should not contain the drought formula, weather-data processing or linked-list implementation. It should call the appropriate class methods.

### 2.2 How the complete system works

Consider a farmer who owns 10 acres of wheat in Bahawalpur.

1. Farmer registration – Member 1

   The farmer enters their name, district, crop and cultivated area. The system creates a unique farmer ID, such as `F001`.
2. Agricultural risk assessment – Member 2

   The system retrieves historical weather records for Bahawalpur and analyses rainfall, temperature, dry spells and relevant crop periods.
3. Policy creation and premium quotation – Member 1

   The farmer selects drought or excessive-heat coverage. The policy is created, and historical weather indicators are used to calculate an indicative premium.
4. Weather trigger evaluation – Member 2

   The system obtains the weather observations for the policy's coverage period and checks whether its predefined conditions have been met.
5. Payout processing – Member 3

   The system receives the trigger result, calculates or records the corresponding payout, checks for duplicate processing and adds the result to the payout history.
6. Financial reporting – Member 3

   The system calculates total premiums, total payouts and loss ratio, and generates the required reports.

This workflow follows the detailed guide's proposed farmer-to-payout sequence, reorganised for three developers.&#x20;

Project-Explanation.txt



### 2.3 The three members' modules

Here is the division I recommend. It retains all four conceptual modules in your detailed guide but combines farmer management with policy management into one development module.

Member 1 – Farmer and Insurance Management

Module 1

Main responsibility: Everything related to farmers, policies and premiums.

Tasks:

- Register, update, search and manage farmers.
- Maintain farmer, crop and location information.
- Create drought and heat insurance policies.
- Implement inheritance and polymorphism.
- Define policy thresholds and coverage.
- Calculate pure and gross premiums using historical loss-cost pricing.
- Maintain farmer and policy records.

Main deliverable: A farmer and insurance management module that produces complete policy objects and premium quotations.

Member 2 – Weather Intelligence and Risk Analysis

Module 2

Main responsibility: Everything related to historical weather, agricultural risk and trigger detection.

Tasks:

- Load and validate historical weather CSV files.
- Process district-specific weather records.
- Calculate seasonal rainfall.
- Calculate consecutive dry spells.
- Count days above the heat threshold.
- Analyse crop-stage weather exposure where data allows.
- Evaluate drought and heat triggers.
- Generate agricultural risk profiles.
- Implement the decision tree and recursive traversal.
- Load district-level wheat yield records for basis-risk analysis.

Main deliverable: Weather indicators, trigger results and district-level agricultural risk information.

Member 3 – Payout, Analytics and Integration

Module 3

Main responsibility: Everything related to payout processing, transactions, reports and application integration.

Tasks:

- Process pending payout requests.
- Prevent duplicate payouts.
- Maintain payout and transaction histories.
- Implement the linked list and payout queue.
- Calculate total premiums and payouts.
- Generate performance reports and loss ratios.
- Implement CSV persistence helpers.
- Develop `main.cpp` and the central menu.
- Integrate and test all three modules.

Main deliverable: A working application that connects the other modules and produces final payout and financial reports.

Workload balancing: Member 3 is the integration lead, not the only person responsible for completing the project. Members 1 and 2 must deliver working, independently tested classes. CSV persistence for each domain should be implemented by its respective owner; Member 3 supplies the shared CSV utility and integrates the results.

## 3. Exact class architecture

This is the most important section for avoiding problems during development.

I recommend agreeing on the following class names before anybody starts writing implementation code.

### 3.1 Member 1 – Farmer and Insurance Management

| Class                        | Purpose                                    |
| ---------------------------- | ------------------------------------------ |
| `Farmer`                     | Stores farmer information                  |
| `Crop`                       | Stores wheat crop type and cultivated area |
| `Location`                   | Stores the farmer's district               |
| `FarmerService`              | Registers, updates and searches farmers    |
| `InsurancePolicy`            | Abstract parent class for insurance        |
| `DroughtPolicy`              | Implements rainfall-based insurance        |
| `HeatPolicy`                 | Implements temperature-based insurance     |
| `PolicyService`              | Creates and manages policies               |
| `PremiumCalculator`          | Calculates insurance premiums              |
| `PricingStrategy`            | Abstract interface for premium pricing     |
| `HistoricalLossCostStrategy` | Implements historical loss-cost pricing    |

Important class relationships

Farmer

Crop

Crop type, area

Location

District

InsurancePolicy

Abstract parent class

DroughtPolicy

Inherits InsurancePolicy

HeatPolicy

Inherits InsurancePolicy

Both specialised policies override the same virtual payout interface.

The common policy attributes should be:

```
class InsurancePolicy {
protected:
    string policyId;
    string farmerId;
    District district;
    CoveragePeriod coveragePeriod;
    double sumInsured;
    double premium;

public:
    virtual double calculatePayout(
        const WeatherIndicators& indicators
    ) const = 0;

    virtual bool isTriggered(
        const WeatherIndicators& indicators
    ) const = 0;

    virtual Peril getPeril() const = 0;

    virtual ~InsurancePolicy() = default;
};
```

For the two child classes:

```
class DroughtPolicy : public InsurancePolicy {
private:
    double strikeRainfallMm;
    double exitRainfallMm;
};
```

```
class HeatPolicy : public InsurancePolicy {
private:
    double temperatureThresholdC;
    int strikeHeatDays;
    int exitHeatDays;
};
```

This gives Member 1 a clear demonstration of abstraction, inheritance, encapsulation and runtime polymorphism.

### 3.2 Member 2 – Weather and Agricultural Risk

| Class              | Purpose                                                    |
| ------------------ | ---------------------------------------------------------- |
| `WeatherRecord`    | Represents one daily weather observation                   |
| `WeatherDataset`   | Stores and manages weather records                         |
| `WeatherAnalyzer`  | Calculates weather indicators                              |
| `WeatherIndex`     | Represents rainfall or temperature-based index information |
| `TriggerEngine`    | Evaluates policy weather triggers                          |
| `RiskProfile`      | Stores an agricultural risk assessment                     |
| `RiskDecisionTree` | Classifies risk using a decision tree                      |
| `RiskTreeNode`     | Represents a node in the decision tree                     |
| `YieldRecord`      | Stores district-level wheat yield information              |
| `YieldDataset`     | Loads and manages yield records                            |
| `CropCalendar`     | Stores the relevant wheat growing periods and crop stages  |

The most important class is `WeatherRecord`.

Its attributes must have the following names:

```
class WeatherRecord {
public:
    string date;
    District district;
    double rainfallMm;
    double minTemperatureC;
    double maxTemperatureC;
};
```

A `WeatherDataset` contains multiple `WeatherRecord` objects, preferably using a vector.

The `WeatherAnalyzer` processes these observations and produces a common result structure:

```
struct WeatherIndicators {
    District district;
    CoveragePeriod period;

    double seasonalRainfallMm;
    double averageMaximumTemperatureC;

    int qualifyingHeatDays;
    int longestDrySpellDays;
    int observationCount;

    double heatDayThresholdC;
};
```

The `TriggerEngine` is especially important because it connects Member 1's policies with Member 2's weather analysis.

Its common public methods should be:

```
class TriggerEngine {
public:
    TriggerResult evaluatePolicy(
        const InsurancePolicy& policy,
        const WeatherIndicators& indicators
    ) const;

    vector<TriggerResult> simulateHistorical(
        const InsurancePolicy& policy,
        const vector<WeatherIndicators>& history
    ) const;
};
```

Here, the trigger engine receives a policy from Member 1 and weather indicators from its own module. It evaluates the policy using the policy's agreed thresholds and payout methods.

### 3.3 Member 3 – Payout and Analytics

| Class                   | Purpose                                                 |
| ----------------------- | ------------------------------------------------------- |
| `Payout`                | Stores an insurance payout                              |
| `PayoutRequest`         | Represents a request waiting for processing             |
| `PayoutManager`         | Processes and manages payouts                           |
| `Transaction`           | Represents a financial transaction                      |
| `TransactionNode`       | Node of the transaction linked list                     |
| `TransactionHistory`    | Maintains transaction history                           |
| `PerformanceReport`     | Calculates insurance financial performance              |
| `BasisRiskAnalyzer`     | Compares triggers with district-level yield information |
| `ApplicationController` | Controls the overall application                        |
| `FileHandler`           | Provides common CSV reading and writing utilities       |

The `Payout` class should have:

```
class Payout {
private:
    string payoutId;
    string policyId;
    string farmerId;
    string seasonLabel;

    Peril peril;
    double measuredIndex;
    double payoutAmount;

    PayoutStatus status;
};
```

The `PayoutManager` should receive trigger results, maintain a queue of pending requests, check for duplicate processing and produce payout records.

The `TransactionHistory` should implement a linked list rather than simply storing everything in a vector. This lets you demonstrate the DSA operations explicitly.

The class responsibilities are based on the detailed guide's proposed design, with additional shared interfaces to make the three-member version implementable.&#x20;

Project-Explanation.txt



## 4. Shared names and interfaces – the agreement all three members must follow

Create one file called:

`common/ProjectTypes.h`

This is the most important shared header. Nobody should independently redefine these structures.

### 4.1 Common enumerations

```
enum class District {
    Bahawalnagar,
    Bahawalpur,
    RahimYarKhan
};

enum class CropType {
    Wheat
};

enum class Peril {
    Drought,
    ExcessiveHeat
};

enum class RiskLevel {
    Low,
    Moderate,
    High
};

enum class PolicyStatus {
    Active,
    Expired,
    Cancelled
};

enum class PayoutStatus {
    Pending,
    Processed,
    Rejected
};
```

All district names in CSV files must be converted into these same enum values.

### 4.2 Common structures

These structures are shared between modules.

```
struct CoveragePeriod {
    string startDate;
    string endDate;
    int seasonYear;
    string seasonLabel;
};

struct WeatherIndicators {
    District district;
    CoveragePeriod period;

    double seasonalRainfallMm;
    double averageMaximumTemperatureC;

    int qualifyingHeatDays;
    int longestDrySpellDays;
    int observationCount;

    double heatDayThresholdC;
};

struct TriggerResult {
    string policyId;
    District district;
    Peril peril;
    int seasonYear;

    double measuredIndex;
    bool activated;

    double payoutFactor;
    double payoutAmount;
};

struct PremiumLoadings {
    double expenseRate;
    double commissionRate;
    double riskMargin;
};

struct PremiumQuote {
    double averageHistoricalPayout;
    double purePremiumRate;
    double purePremium;
    double grossPremium;
};

struct RiskMetrics {
    double droughtTriggerFrequency;
    double heatTriggerFrequency;
    int seasonsAnalysed;
};

struct YieldRecord {
    int year;
    District district;

    double wheatArea;
    double wheatProduction;
    double wheatYield;

    string areaUnit;
    string productionUnit;
    string yieldUnit;
    string source;
};
```

The structures above should be placed in `ProjectTypes.h`, along with the required includes and namespace.

Why is this important?

Imagine Member 2 returns this:

```
struct WeatherIndicators {
    double rainfall;
};
```

But Member 1 expects:

```
struct WeatherIndicators {
    double totalRainfall;
};
```

Even though both mean the same thing, their code will not integrate without changes.

This shared header prevents that problem.

### 4.3 Naming conventions

Agree on these rules:

| Item                 | Convention                         | Example                     |
| -------------------- | ---------------------------------- | --------------------------- |
| Classes              | PascalCase                         | `WeatherAnalyzer`           |
| Structures           | PascalCase                         | `WeatherIndicators`         |
| Functions            | camelCase                          | `calculatePayout()`         |
| Variables            | camelCase                          | `sumInsured`                |
| Private attributes   | camelCase with trailing underscore | `sumInsured_`               |
| Enums                | PascalCase                         | `District::Bahawalpur`      |
| Constants            | UPPER_SNAKE_CASE                   | `DEFAULT_DRY_DAY_THRESHOLD` |
| Header files         | PascalCase                         | `WeatherAnalyzer.h`         |
| Implementation files | PascalCase                         | `WeatherAnalyzer.cpp`       |

Use the same names across all headers, implementation files and function calls.

## 5. Exact function names and responsibilities

The following is the shared function contract. Members can implement their own internal logic, but they should not independently change these public names and parameters.

### Member 1 – public functions

| Class                        | Function             | Return type                           |
| ---------------------------- | -------------------- | ------------------------------------- |
| `FarmerService`              | `registerFarmer()`   | `bool`                                |
| `FarmerService`              | `updateFarmer()`     | `bool`                                |
| `FarmerService`              | `findFarmerById()`   | `const Farmer*`                       |
| `FarmerService`              | `getAllFarmers()`    | `vector<Farmer>`                      |
| `PolicyService`              | `addPolicy()`        | `bool`                                |
| `PolicyService`              | `findPolicyById()`   | `shared_ptr<InsurancePolicy>`         |
| `PolicyService`              | `getAllPolicies()`   | `vector<shared_ptr<InsurancePolicy>>` |
| `DroughtPolicy`              | `isTriggered()`      | `bool`                                |
| `DroughtPolicy`              | `calculatePayout()`  | `double`                              |
| `DroughtPolicy`              | `getMeasuredIndex()` | `double`                              |
| `HeatPolicy`                 | `isTriggered()`      | `bool`                                |
| `HeatPolicy`                 | `calculatePayout()`  | `double`                              |
| `HeatPolicy`                 | `getMeasuredIndex()` | `double`                              |
| `PremiumCalculator`          | `calculatePremium()` | `PremiumQuote`                        |
| `HistoricalLossCostStrategy` | `calculate()`        | `PremiumQuote`                        |

For example, the premium calculator's agreed interface is:

```
PremiumQuote calculatePremium(
    const InsurancePolicy& policy,
    const vector<WeatherIndicators>& historicalSeasons,
    const PremiumLoadings& loadings
) const;
```

It accepts historical weather indicators rather than downloading or processing weather data itself. That work belongs to Member 2.

### Member 2 – public functions

| Class              | Function                      | Return type             |
| ------------------ | ----------------------------- | ----------------------- |
| `WeatherDataset`   | `loadFromCSV()`               | `bool`                  |
| `WeatherDataset`   | `getRecords()`                | `vector<WeatherRecord>` |
| `WeatherDataset`   | `sortByDistrictAndDate()`     | `void`                  |
| `WeatherAnalyzer`  | `calculateIndicators()`       | `WeatherIndicators`     |
| `WeatherAnalyzer`  | `calculateSeasonalRainfall()` | `double`                |
| `WeatherAnalyzer`  | `countQualifyingHeatDays()`   | `int`                   |
| `WeatherAnalyzer`  | `calculateLongestDrySpell()`  | `int`                   |
| `TriggerEngine`    | `evaluatePolicy()`            | `TriggerResult`         |
| `TriggerEngine`    | `simulateHistorical()`        | `vector<TriggerResult>` |
| `RiskDecisionTree` | `classify()`                  | `RiskLevel`             |
| `RiskDecisionTree` | `classifyRecursive()`         | `RiskLevel`             |
| `RiskDecisionTree` | `traversePreOrder()`          | `void`                  |
| `YieldDataset`     | `loadFromCSV()`               | `bool`                  |
| `CropCalendar`     | `loadFromCSV()`               | `bool`                  |
| `CropCalendar`     | `getStages()`                 | `vector<CropStage>`     |

The core weather analyzer function should use this interface:

```
WeatherIndicators calculateIndicators(
    const WeatherDataset& dataset,
    District district,
    const CoveragePeriod& period,
    double heatThresholdC,
    double dryDayThresholdMm
) const;
```

Notice that Member 2 does not return a vague string such as `"High Risk"` as the result of weather analysis. It returns properly structured information.

### Member 3 – public functions

| Class                   | Function                    | Return type          |
| ----------------------- | --------------------------- | -------------------- |
| `PayoutManager`         | `enqueuePayout()`           | `bool`               |
| `PayoutManager`         | `processNextPayout()`       | `bool`               |
| `PayoutManager`         | `hasAlreadyProcessed()`     | `bool`               |
| `PayoutManager`         | `getAllPayouts()`           | `vector<Payout>`     |
| `PayoutManager`         | `calculateCombinedPayout()` | `double`             |
| `TransactionHistory`    | `append()`                  | `void`               |
| `TransactionHistory`    | `findById()`                | `const Transaction*` |
| `TransactionHistory`    | `removeById()`              | `bool`               |
| `TransactionHistory`    | `displayAll()`              | `void`               |
| `TransactionHistory`    | `size()`                    | `size_t`             |
| `PerformanceReport`     | `generate()`                | `PerformanceReport`  |
| `PerformanceReport`     | `calculateLossRatio()`      | `double`             |
| `PerformanceReport`     | `printReport()`             | `void`               |
| `BasisRiskAnalyzer`     | `analyze()`                 | `BasisRiskReport`    |
| `ApplicationController` | `run()`                     | `void`               |
| `ApplicationController` | `showMainMenu()`            | `void`               |
| `FileHandler`           | `readCsvRows()`             | `bool`               |
| `FileHandler`           | `writeCsvRows()`            | `bool`               |
| `FileHandler`           | `appendCsvRow()`            | `bool`               |

Use `const` appropriately for methods that do not modify the object. Methods that can fail should return a success/failure value and provide an error message through a `string& error` parameter.

### 5.1 Critical interfaces between members

These are the handovers that must be tested before integrating everything.

Handover 1: Member 1 → Member 2

Policy definitions and thresholds

`InsurancePolicy`, `DroughtPolicy`, `HeatPolicy`

Handover 2: Member 2 → Member 1

Historical information needed for premium calculations

`vector<WeatherIndicators>`

Handover 3: Member 1 + Member 2 → Member 3

Policy and trigger information

`InsurancePolicy` + `TriggerResult`

Handover 4: Member 3 → Complete application

Processed results

`Payout` + `Transaction` + `PerformanceReport`

One important implementation decision: `InsurancePolicy::calculatePayout()` must be the authoritative implementation of each policy's payout formula. Member 2's `TriggerEngine` should call the policy's agreed methods rather than writing a second drought or heat formula. This prevents two members from producing different payout amounts from identical weather data.

## 6. Financial calculations – one agreed mathematical model

All members must use the same mathematical definitions.

These formulas come directly from the detailed project explanation.&#x20;

Project-Explanation.txt



### 6.1 Sum insured

For the proposed per-acre coverage model:

\\[ S=\text{Cultivated Area}\times\text{Coverage per Acre} \\]

For example:

\\[ S=10\times10,000=100,000 \\]

Illustrative value: PKR 100,000.

### 6.2 Drought payout

\\[ P_d=S\times \min\left(1,\max\left(0, \frac{R_s-R}{R_s-R_e}\right)\right) \\]

Where:

- \\(S\\): Sum insured.
- \\(R_s\\): Strike rainfall.
- \\(R_e\\): Exit rainfall.
- \\(R\\): Actual seasonal rainfall.

The validation condition is:

\\[ R_s>R_e \\]

Agreed test case

| Parameter       | Value       |
| --------------- | ----------- |
| Sum insured     | PKR 100,000 |
| Strike rainfall | 100 mm      |
| Exit rainfall   | 40 mm       |
| Actual rainfall | 70 mm       |

\\[ P_d=100000\times\frac{100-70}{100-40} \\]

# PKR 50,000

Both Member 1 and Member 3 must obtain the same final result when testing this calculation.

### 6.3 Excessive-heat payout

\\[ P_h=S\times \min\left(1,\max\left(0, \frac{H-H_s}{H_e-H_s}\right)\right) \\]

Where:

- \\(H\\): Actual qualifying heat days.
- \\(H_s\\): Strike heat days.
- \\(H_e\\): Exit heat days.

The validation condition is:

\\[ H_e>H_s \\]

Agreed test case

| Parameter   | Value       |
| ----------- | ----------- |
| Sum insured | PKR 100,000 |
| Strike      | 3 heat days |
| Exit        | 9 heat days |
| Actual      | 6 heat days |

\\[ P_h=100000\times\frac{6-3}{9-3} \\]

# PKR 50,000

The actual temperature threshold used to count qualifying heat days must be selected from documented agricultural evidence. The example thresholds above are not final agronomic recommendations.

### 6.4 Combined payout limit

When both risks are included in one coverage package:

\\[ P\_{\text{total}}=\min(S,P_d+P_h) \\]

For example:

- Drought payout: PKR 50,000.
- Heat payout: PKR 70,000.
- Combined insured limit: PKR 100,000.

\\[ P\_{\text{total}}=PKR\ 100,000 \\]

The team must treat the sum insured as the shared package limit in this case. Two independent policies with separate coverage limits should not accidentally be treated as one shared limit.

### 6.5 Premium calculation

Historical average payout:

\\[ \overline{P}= \frac{\sum\_{i=1}^{n}P_i}{n} \\]

Pure premium rate:

\\[ r=\frac{\overline{P}}{S} \\]

Gross premium:

\\[ G=\frac{\overline{P}}{1-e-c-m} \\]

Where:

- \\(e\\): Expense loading.
- \\(c\\): Commission loading.
- \\(m\\): Risk/profit margin.

The denominator must be greater than zero.

Example:

| Parameter                 | Value      |
| ------------------------- | ---------- |
| Average historical payout | PKR 20,000 |
| Expense loading           | 10%        |
| Commission                | 5%         |
| Risk/profit margin        | 5%         |

\\[ G=\frac{20,000}{1-0.10-0.05-0.05} \\]

\\[ \boxed{G=PKR\ 25,000} \\]

Very important: The premium calculator must replay the same policy across historical seasons. It must not simply assign a fixed premium to every farmer.

### 6.6 Loss ratio

\\[ \text{Loss Ratio}= \frac{\text{Total Payouts}}{\text{Total Premiums}}\times100 \\]

Test example:

\\[ \frac{700,000}{1,000,000}\times100=70\\% \\]

The application should handle zero total premium separately instead of attempting division by zero.

## 7. Data structures and algorithms – where each one will be implemented

Your PDF explicitly requires all these DSA concepts, so we should not leave any out.&#x20;

Project_Proposal.pdf



However, every data structure must have a real purpose inside Aasra.

| DSA concept | Where we will implement it                 | Exact structure / class                                              |
| ----------- | ------------------------------------------ | -------------------------------------------------------------------- |
| Arrays      | Weather observations                       | `vector<WeatherRecord>`                                              |
| Linked List | Transaction history                        | `TransactionHistory`, `TransactionNode`                              |
| Stack       | Undo recent policy-setting changes         | `stack<PolicySnapshot>`                                              |
| Queue       | Pending payout processing                  | `queue<PayoutRequest>`                                               |
| Maps        | Farmer and policy lookup                   | `map<string, Farmer>` and `map<string, shared_ptr<InsurancePolicy>>` |
| Searching   | Farmer and weather retrieval               | `linearSearch()`, `binarySearchWeatherByDate()`                      |
| Sorting     | Rank agricultural risk profiles            | `mergeSortRiskProfiles()`                                            |
| Trees       | Agricultural risk classification           | `RiskDecisionTree`, `RiskTreeNode`                                   |
| Recursion   | Decision-tree classification and traversal | `classifyRecursive()`, `traversePreOrder()`                          |
| Big O       | Algorithm efficiency evaluation            | Complexity analysis of implemented operations                        |

### 7.1 Arrays and vectors

Owner: Member 2

The weather dataset has a variable number of observations, so use:

```
vector<WeatherRecord> weatherRecords;
```

For example, the vector stores daily observations:

```
WeatherRecord 1
WeatherRecord 2
WeatherRecord 3
...
WeatherRecord N
```

The weather analyzer processes these records to calculate seasonal rainfall.

\\[ \text{Time Complexity}=O(n) \\]

Here, \\(n\\) represents the number of observations.

A `vector` is a dynamic array. Should your teacher specifically require traditional fixed-size arrays, also demonstrate a small fixed-size array, such as seven daily rainfall values.

### 7.2 Linked lists

Owner: Member 3

Create a custom singly linked list to maintain transaction history.

```
TransactionNode
       |
       v
TransactionNode
       |
       v
TransactionNode
       |
      NULL
```

Each node contains:

- A `Transaction` object.
- A pointer to the next node.

Required operations:

```
append();
findById();
removeById();
displayAll();
```

Using a tail pointer, insertion at the end can be \\(O(1)\\). Searching and deleting by ID require \\(O(n)\\) in the general case.

### 7.3 Stacks

Owner: Member 1

Use a stack to support undo operations for recent policy configuration changes.

```
stack<PolicySnapshot> undoStack;
```

Example:

A policy threshold changes from 100 mm to 90 mm. The previous configuration is saved before the update.

When the user selects Undo, the previous configuration can be restored.

Operations:

```
undoStack.push(snapshot);
undoStack.top();
undoStack.pop();
```

Time complexity: \\(O(1)\\) for these basic operations.

Do not use this feature to reverse completed payouts. It should handle editable configuration changes.

### 7.4 Queues

Owner: Member 3

Use a queue to process payout requests in the order they arrive.

```
queue<PayoutRequest> pendingPayouts;
```

Example:

```
Front
  |
  v
Request 1 -> Request 2 -> Request 3
                              |
                              v
                             Rear
```

Required operations:

```
enqueuePayout();
processNextPayout();
```

This demonstrates FIFO (First In, First Out).

### 7.5 Maps

Owner: Member 1

Maintain farmer records using:

```
map<string, Farmer> farmersById;
```

Maintain insurance policies using:

```
map<string, shared_ptr<InsurancePolicy>> policiesById;
```

For example:

```
farmersById.find("F001");
```

A `std::map` generally provides:

\\[ O(\log n) \\]

lookup, insertion and deletion.

### 7.6 Trees and recursion

Owner: Member 2

This is an important DSA requirement that should receive special attention.

Use a binary decision tree for agricultural risk classification.

Weather Risk Assessment

Check drought trigger frequency

Below threshold

Check heat frequency

Moderate / Low

At or above threshold

High drought exposure

High

Illustrative decision-tree structure; classification thresholds must be configured and documented.

The actual tree is implemented with `RiskTreeNode` objects.

The two important functions are:

```
RiskLevel classifyRecursive(
    const RiskTreeNode* node,
    const RiskMetrics& metrics
) const;
```

```
void traversePreOrder(
    const RiskTreeNode* node
) const;
```

This demonstrates:

- Tree construction.
- Parent-child relationships.
- Recursive decision-making.
- Tree traversal.

One important distinction: this tree classifies historical agricultural exposure. It does not replace the actual rainfall and temperature trigger formulas.

The classification thresholds are assumptions until calibrated with documented data.

### 7.7 Sorting and searching

Owner: Member 2, with search operations also in Member 1

We will implement:

| Algorithm     | Application                                 | Complexity       |
| ------------- | ------------------------------------------- | ---------------- |
| Linear search | Find a farmer in an unsorted collection     | \\(O(n)\\)       |
| Binary search | Find a date in sorted weather records       | \\(O(\log n)\\)  |
| Merge sort    | Sort farmers or risk profiles by risk score | \\(O(n\log n)\\) |
| Bubble sort   | Small DSA demonstration, if required        | \\(O(n^2)\\)     |

Binary search must only be used when the relevant records are sorted according to the same key used by the search.

### 7.8 Big O summary

These are the complexities your members should be prepared to explain during the demonstration.

| Operation                        | Time complexity  |
| -------------------------------- | ---------------- |
| Calculate seasonal rainfall      | \\(O(n)\\)       |
| Count heat days                  | \\(O(n)\\)       |
| Traverse transaction linked list | \\(O(n)\\)       |
| Map lookup                       | \\(O(\log n)\\)  |
| Stack push/pop                   | \\(O(1)\\)       |
| Queue enqueue/dequeue            | \\(O(1)\\)       |
| Binary search                    | \\(O(\log n)\\)  |
| Merge sort                       | \\(O(n\log n)\\) |
| Full tree traversal              | \\(O(n)\\)       |

These complexities assume the stated implementations. Each member must calculate the complexity of their actual code rather than simply copying the table.

## 8. Complete folder structure

Create one shared project folder and put all modules inside it.

I recommend this exact structure:

```
AASRA/
│
├── main.cpp
│
├── common/
│   └── ProjectTypes.h
│
├── storage/
│   ├── FileHandler.h
│   └── FileHandler.cpp
│
├── farmer/
│   ├── Farmer.h
│   ├── Farmer.cpp
│   ├── Crop.h
│   ├── Crop.cpp
│   ├── Location.h
│   ├── Location.cpp
│   ├── FarmerService.h
│   └── FarmerService.cpp
│
├── insurance/
│   ├── InsurancePolicy.h
│   ├── DroughtPolicy.h
│   ├── DroughtPolicy.cpp
│   ├── HeatPolicy.h
│   ├── HeatPolicy.cpp
│   ├── PolicyService.h
│   ├── PolicyService.cpp
│   ├── PricingStrategy.h
│   ├── HistoricalLossCostStrategy.h
│   ├── HistoricalLossCostStrategy.cpp
│   ├── PremiumCalculator.h
│   └── PremiumCalculator.cpp
│
├── weather/
│   ├── WeatherRecord.h
│   ├── WeatherDataset.h
│   ├── WeatherDataset.cpp
│   ├── WeatherAnalyzer.h
│   ├── WeatherAnalyzer.cpp
│   ├── WeatherIndex.h
│   ├── TriggerEngine.h
│   ├── TriggerEngine.cpp
│   ├── RiskProfile.h
│   ├── RiskDecisionTree.h
│   ├── RiskDecisionTree.cpp
│   ├── RiskTreeNode.h
│   ├── YieldDataset.h
│   ├── YieldDataset.cpp
│   ├── CropCalendar.h
│   └── CropCalendar.cpp
│
├── analytics/
│   ├── Payout.h
│   ├── Payout.cpp
│   ├── PayoutManager.h
│   ├── PayoutManager.cpp
│   ├── PayoutRequest.h
│   ├── Transaction.h
│   ├── TransactionNode.h
│   ├── TransactionHistory.h
│   ├── TransactionHistory.cpp
│   ├── PerformanceReport.h
│   ├── PerformanceReport.cpp
│   ├── BasisRiskAnalyzer.h
│   └── BasisRiskAnalyzer.cpp
│
├── data/
│   ├── raw/
│   ├── processed/
│   │   ├── weather.csv
│   │   ├── crop_yields.csv
│   │   └── crop_calendar.csv
│   │
│   └── application/
│       ├── farmers.csv
│       ├── policies.csv
│       ├── payouts.csv
│       └── transactions.csv
│
├── reports/
│
└── tests/
    ├── test_farmer.cpp
    ├── test_policy.cpp
    ├── test_weather.cpp
    └── test_payout.cpp
```

Use `.h` files for declarations and `.cpp` files for implementations.

`ProjectTypes.h` and `FileHandler.h/.cpp` are shared infrastructure. The members must agree on their interfaces before using them.

### 8.1 Ownership of folders

| Folder              | Responsible member                                      |
| ------------------- | ------------------------------------------------------- |
| `farmer/`           | Member 1                                                |
| `insurance/`        | Member 1                                                |
| `weather/`          | Member 2                                                |
| `analytics/`        | Member 3                                                |
| `main.cpp`          | Member 3                                                |
| `common/`           | All three agree; one member maintains the file          |
| `storage/`          | Member 3 supplies the common utility                    |
| `data/processed/`   | Member 2                                                |
| `data/application/` | Each domain owner maintains their own CSV records       |
| `tests/`            | Each member tests their own module; Member 3 integrates |

## 9. CSV formats – standardise these before implementation

The detailed guide proposes CSV as the initial storage mechanism. It also stresses preserving original source files and validating missing and duplicate observations.&#x20;

Project-Explanation.txt



I recommend these exact headers.

1\. `weather.csv`

```
date,district,rainfall_mm,tmin_c,tmax_c,source
2020-01-01,Bahawalpur,2.4,9.2,23.1,ERA5-Land
2020-01-02,Bahawalpur,0.0,10.1,24.5,ERA5-Land
```

2\. `crop_yields.csv`

```
year,district,wheat_area,wheat_area_unit,wheat_production,production_unit,wheat_yield,yield_unit,source
```

3\. `crop_calendar.csv`

```
district,crop,season,stage,start_date,end_date
```

4\. `farmers.csv`

```
farmer_id,name,district,crop,area_acres
```

5\. `policies.csv`

```
policy_id,farmer_id,policy_type,district,start_date,end_date,sum_insured,premium,status,strike_rainfall_mm,exit_rainfall_mm,heat_temperature_threshold_c,strike_heat_days,exit_heat_days
```

6\. `payouts.csv`

```
payout_id,policy_id,farmer_id,season_year,peril,measured_index,payout_amount,status
```

7\. `transactions.csv`

```
transaction_id,payout_id,amount_pkr,transaction_date,status
```

These are the proposed application schemas, not datasets supplied by the two original documents.

Agree on these rules:

- Dates must use `YYYY-MM-DD`.
- Rainfall must be represented in millimetres.
- Temperature must be represented in Celsius.
- Financial amounts must use PKR.
- District names must have consistent spelling.
- Crop area and yield units must be explicitly documented.
- Missing observations must not automatically be converted into zero rainfall.
- Duplicate date/district weather observations must be checked.
- The original downloaded datasets must remain separate from processed CSV files.

For your existing weather-data preparation workflow, the C++ program should load the cleaned daily CSV rather than attempting to interpret the original GRIB files itself.

## 10. Final public interface examples

To remove any ambiguity about function parameters, I recommend that each member creates the following header declarations first.

### A. FarmerService.h

```
class FarmerService {
private:
    map<string, Farmer> farmersById;

public:
    bool registerFarmer(
        const Farmer& farmer,
        string& error
    );

    bool updateFarmer(
        const Farmer& farmer,
        string& error
    );

    const Farmer* findFarmerById(
        const string& farmerId
    ) const;

    vector<Farmer> getAllFarmers() const;
};
```

### B. PolicyService.h

```
class PolicyService {
private:
    map<string, shared_ptr<InsurancePolicy>> policiesById;

public:
    bool addPolicy(
        const shared_ptr<InsurancePolicy>& policy,
        string& error
    );

    shared_ptr<InsurancePolicy> findPolicyById(
        const string& policyId
    ) const;

    vector<shared_ptr<InsurancePolicy>> getAllPolicies() const;
};
```

### C. WeatherDataset.h

```
class WeatherDataset {
private:
    vector<WeatherRecord> records;

public:
    bool loadFromCSV(
        const string& filePath,
        string& error
    );

    vector<WeatherRecord> getRecords(
        District district,
        const CoveragePeriod& period
    ) const;

    void sortByDistrictAndDate();
};
```

### D. WeatherAnalyzer.h

```
class WeatherAnalyzer {
public:
    WeatherIndicators calculateIndicators(
        const WeatherDataset& dataset,
        District district,
        const CoveragePeriod& period,
        double heatThresholdC,
        double dryDayThresholdMm
    ) const;

    double calculateSeasonalRainfall(
        const vector<WeatherRecord>& records
    ) const;

    int countQualifyingHeatDays(
        const vector<WeatherRecord>& records,
        double heatThresholdC
    ) const;

    int calculateLongestDrySpell(
        const vector<WeatherRecord>& records,
        double dryDayThresholdMm
    ) const;
};
```

### E. InsurancePolicy.h – the final shared interface

Include these additional accessors in the earlier abstract class definition. They are necessary for the other members to use the policy safely and consistently.

```
class InsurancePolicy {
public:
    virtual bool isTriggered(
        const WeatherIndicators& indicators
    ) const = 0;

    virtual double getMeasuredIndex(
        const WeatherIndicators& indicators
    ) const = 0;

    virtual double calculatePayout(
        const WeatherIndicators& indicators
    ) const = 0;

    virtual Peril getPeril() const = 0;

    virtual double getHeatTemperatureThresholdC() const {
        return 0.0;
    }

    virtual double getSumInsured() const = 0;

    virtual string getPolicyId() const = 0;

    virtual string getFarmerId() const = 0;

    virtual ~InsurancePolicy() = default;
};
```

`HeatPolicy` overrides `getHeatTemperatureThresholdC()` to expose its threshold. `DroughtPolicy` does not need a temperature threshold.

### F. TriggerEngine.h

```
class TriggerEngine {
public:
    TriggerResult evaluatePolicy(
        const InsurancePolicy& policy,
        const WeatherIndicators& indicators
    ) const;

    vector<TriggerResult> simulateHistorical(
        const InsurancePolicy& policy,
        const vector<WeatherIndicators>& history
    ) const;
};
```

The logic is:

1. Receive the policy.
2. Receive the relevant weather indicators.
3. Retrieve the measured weather index.
4. Call `policy.isTriggered()`.
5. Call `policy.calculatePayout()`.
6. Store the information in a `TriggerResult`.

### G. PayoutManager.h

```
class PayoutManager {
private:
    queue<PayoutRequest> pendingPayouts;
    map<string, Payout> payoutsById;
    set<string> processedPolicySeasons;

public:
    bool enqueuePayout(
        const TriggerResult& result,
        string& error
    );

    bool processNextPayout(
        Payout& payout,
        string& error
    );

    bool hasAlreadyProcessed(
        const string& policyId,
        int seasonYear,
        Peril peril
    ) const;

    double calculateCombinedPayout(
        double sumInsured,
        double droughtPayout,
        double heatPayout
    ) const;

    vector<Payout> getAllPayouts() const;
};
```

For duplicate prevention, use a unique processing key based on policy ID, season and peril. This avoids generating the same payout twice.

### H. PerformanceReport.h

```
class PerformanceReport {
private:
    int totalPolicies;
    double totalPremiums;
    double totalPayouts;
    double lossRatio;

public:
    static PerformanceReport generate(
        const vector<shared_ptr<InsurancePolicy>>& policies,
        const vector<Payout>& payouts
    );

    double calculateLossRatio() const;

    void printReport() const;
};
```

The implementation should calculate totals using the actual application records, not manually entered demonstration figures.

### I. FileHandler.h

```
class FileHandler {
public:
    static bool readCsvRows(
        const string& filePath,
        vector<vector<string>>& rows,
        string& error
    );

    static bool writeCsvRows(
        const string& filePath,
        const vector<string>& header,
        const vector<vector<string>>& rows,
        string& error
    );

    static bool appendCsvRow(
        const string& filePath,
        const vector<string>& row,
        string& error
    );
};
```

The shared `FileHandler` handles CSV mechanics. Each domain class remains responsible for converting CSV fields into its own objects.

## 11. How to demonstrate all OOP concepts

Your proposal lists six major OOP concepts. Here is exactly where each should appear.

| OOP concept                  | Implementation in Aasra                                                            |
| ---------------------------- | ---------------------------------------------------------------------------------- |
| Classes and Objects          | `Farmer`, `WeatherRecord`, `InsurancePolicy`, `Payout`                             |
| Encapsulation                | Private farmer, policy and financial attributes with validated methods             |
| Abstraction                  | Abstract `InsurancePolicy` and `PricingStrategy`                                   |
| Inheritance                  | `DroughtPolicy` and `HeatPolicy` inherit from `InsurancePolicy`                    |
| Polymorphism                 | Calling `calculatePayout()` through an `InsurancePolicy` reference                 |
| Constructors and Destructors | Constructors for all major entities; virtual destructor for the abstract policy    |
| Composition                  | `Farmer` contains `Crop` and `Location`; `WeatherDataset` contains weather records |

One particularly strong demonstration of polymorphism would be:

```
vector<shared_ptr<InsurancePolicy>> policies;

policies.push_back(
    make_shared<DroughtPolicy>(...)
);

policies.push_back(
    make_shared<HeatPolicy>(...)
);

for (const auto& policy : policies) {
    double payout = policy->calculatePayout(indicators);
}
```

Both policy types use the same interface, but their calculations differ.

This is a meaningful demonstration of runtime polymorphism.

Use constructors to validate initial values, and use smart pointers for dynamically allocated policies to avoid manual memory-management problems.

## 12. Development and integration order

Do not let all members independently complete their entire module and then attempt integration at the end.

That is a risky development approach.

Follow this order instead.

1. Stage 1 – Shared design

   All three members agree on:
   - `ProjectTypes.h`
   - Class names
   - Function names
   - Attribute names
   - Return types
   - CSV formats
   No independent implementation should change the shared interfaces.
2. Stage 2 – Header files

   Every member creates their `.h` files first.

   For example, Member 2 must create `WeatherAnalyzer.h` before Member 3 starts using its functions.

   All members should compile the project with empty or temporary implementations where necessary.
3. Stage 3 – Independent implementation

   Member 1 implements and tests farmers, policies and premiums.

   Member 2 implements and tests weather processing, risk and triggers.

   Member 3 implements and tests payouts, transactions and reports.
4. Stage 4 – Pairwise integration

   First connect Member 1 and Member 2.

   Test whether a policy can receive historical weather indicators and produce an accurate trigger and premium.

   Next connect Member 2 and Member 3.

   Verify that every trigger result can become a payout request and be processed correctly.
5. Stage 5 – Complete application

   Member 3 integrates `main.cpp`, the central menu and all module services.

   Run a complete farmer-to-policy-to-weather-trigger-to-payout scenario.
6. Stage 6 – Final validation

   Verify mathematical results, DSA implementations, CSV persistence, duplicate prevention, invalid input handling and reporting.

### Git/repository recommendation

Keep one shared Git repository.

Use separate branches:

```
main
member1-farmer-insurance
member2-weather
member3-analytics
```

Once the common headers are agreed, changes to those headers should be reviewed by all three members before merging.

Do not create three separate copies of `ProjectTypes.h`.

## 13. Important project decisions you must settle

After reviewing the two documents, these are the issues I would specifically address before coding.

### 13.1 Weather data and agricultural research

The detailed explanation proposes:

| Dataset                | Purpose                            | Proposed source                         |
| ---------------------- | ---------------------------------- | --------------------------------------- |
| Historical rainfall    | Drought assessment                 | ERA5-Land                               |
| Historical temperature | Heat assessment                    | ERA5-Land                               |
| Additional rainfall    | Cross-checking rainfall            | CHIRPS                                  |
| Station observations   | Weather validation where available | PMD                                     |
| District wheat yield   | Basis-risk analysis                | Punjab Agriculture Department / PBS     |
| Wheat growth stages    | Stage-specific risk assessment     | Agricultural research and crop calendar |

The master guide proposes ERA5-Land as the primary source, CHIRPS as an additional rainfall source and PMD as a potential source. Actual availability must be confirmed.&#x20;

Project-Explanation.txt



The important architectural decision is:

Member 2 owns weather-data processing, but the application receives cleaned, standardised daily CSV records.

Keep the original GRIB files separate from the final application dataset.

### 13.2 Historical calibration and back-testing

Your detailed explanation proposes:

- Calibration: 2001–2018.
- Back-testing: 2019–2025.

These are provisional periods, not compulsory dates.&#x20;

Project-Explanation.txt



Your team should use the years for which complete and consistent crop seasons are available.

The important point is that you should not establish thresholds and test them on exactly the same historical seasons.

### 13.3 Basis risk

Do not claim that Aasra can determine the exact damage suffered by an individual farmer.

Your dataset provides district-level or grid-based weather information. District-level wheat yield provides broader agricultural evidence, not individual farmer losses.

Therefore:

- The risk profile describes historical weather exposure.
- The weather trigger determines whether the predefined index condition has been met.
- The basis-risk analysis compares weather triggers with available district-level yield patterns.

This distinction is essential to your project's credibility.&#x20;

Project-Explanation.txt



### 13.4 Classes that should remain optional

The detailed guide also mentions `Claim` and `Insurer`.

I would not add them to the essential implementation initially.

- `Claim` is unnecessary for the basic automatic parametric payout workflow unless you introduce a manual review or dispute process.
- `Insurer` is optional because `PerformanceReport` already calculates insurer-level financial totals.

This avoids creating classes that duplicate existing responsibilities.

### 13.5 Additional structures to define

For completeness, add these shared structures to your design:

```
struct CropStage {
    string stageName;
    CoveragePeriod period;
};

struct BasisRiskReport {
    int seasonsAnalysed;
    int triggeredSeasons;
    double averageYieldTriggered;
    double averageYieldNotTriggered;
};

struct PayoutRequest {
    TriggerResult triggerResult;
};

struct Transaction {
    string transactionId;
    string payoutId;

    double amount;
    string transactionDate;

    string status;
};

struct PolicySnapshot {
    string policyId;

    double previousStrikeRainfallMm;
    double previousExitRainfallMm;

    double previousTemperatureThresholdC;
    int previousStrikeHeatDays;
    int previousExitHeatDays;
};
```

Use these exact names wherever they appear.

## 14. Final checklist before your team starts coding

Team readiness

## 0/11

All three members have agreed on the module division.

ProjectTypes.h has been created and approved by everyone.

All class names and function signatures are finalised.

Drought and heat policy formulas are agreed upon.

Weather CSV format has been standardised.

Crop yield units and sources have been documented.

Farmer, policy, payout and transaction CSV formats are agreed upon.

Every member has created the required header files.

Each member has assigned DSA responsibilities.

The Git repository and folder structure have been created.

A shared set of test cases has been prepared.

Mark each item after the team has actually completed it.

## 15. My final recommendation

Your project should be developed in this order:

1. Research and data preparation

   Confirm historical weather, wheat yield and crop-calendar availability.
2. Financial model

   Agree on policy thresholds, payout calculations and premium assumptions.
3. System design

   Finalise class diagrams, common structures, function interfaces and folder ownership.
4. Independent coding

   Each member implements and tests their assigned module.
5. Integration

   Connect all three modules and test the complete application.
6. Final validation

   Verify outputs, DSA concepts, OOP implementation, mathematical accuracy and project limitations.

Three rules I would insist on as your project lead:

1. No member changes an agreed class or function name without informing the other two.
2. No member writes their own version of another member's calculation.
3. No arbitrary weather thresholds or fabricated data should be presented as research findings.

The project should remain an academic C++ simulation, not be presented as a commercially operational insurance service.

The next useful development deliverable is the actual shared C++ starter code: `ProjectTypes.h`, all three module header files, and the initial `main.cpp`, with these exact names and interfaces. This should be established before the three members start implementing their individual `.cpp` files.