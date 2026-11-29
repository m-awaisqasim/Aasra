# KISAAN AASRA — Team Work Guidelines

Project type: C++ console-based parametric crop insurance application\
Team: 3 members\
Project scope: Wheat farmers in Bahawalnagar, Bahawalpur and Rahim Yar Khan, with drought and excessive-heat insurance.

These instructions follow our agreed three-member division. The master guide describes four modules, so we have combined the farmer and insurance responsibilities into Member 1's work. All three members must build parts of one integrated application, not separate programs.&#x20;

Project_Proposal.pdf

Project-Explanation.txt



## Member 1 — Farmer, Insurance Policy & Premium Management

Main responsibility: Farmer and insurance records

Your tasks:

1. Register farmers and assign unique Farmer IDs.
2. Store farmer name, district, crop and cultivated area.
3. Manage wheat crop and location information.
4. Create drought and excessive-heat insurance policies.
5. Store policy ID, Farmer ID, coverage period and sum insured.
6. Define and store policy trigger thresholds agreed by the team.
7. Calculate indicative pure and gross insurance premiums.
8. Allow users to view and compare insurance policies.

Proposed classes:

- `Farmer`
- `Crop`
- `Location`
- `InsurancePolicy`
- `DroughtPolicy`
- `HeatPolicy`
- `PremiumCalculator`
- `PricingStrategy`

OOP concepts to demonstrate:

- Encapsulation in farmer and policy information.
- Inheritance through `DroughtPolicy` and `HeatPolicy`.
- Polymorphism through policy-specific calculations.
- Composition between farmer, crop and location objects.

DSA concepts:

- `map` for Farmer ID and Policy ID lookup.
- `stack` for undoing recent policy configuration changes.
- Searching and sorting records.

Your final deliverable: A working farmer and insurance management module that can register farmers, create policies and generate premium quotes.

## Member 2 — Weather Intelligence & Risk Assessment

Main responsibility: Historical weather analysis

Your tasks:

1. Collect and organise historical rainfall and temperature data.
2. Work with the three project districts.
3. Load weather data from the agreed CSV format.
4. Calculate seasonal rainfall.
5. Calculate average and maximum temperatures where required.
6. Calculate consecutive dry spells.
7. Count qualifying excessive-heat days.
8. Analyse weather conditions during relevant wheat growth stages.
9. Evaluate drought and heat triggers using the policy thresholds.
10. Produce a weather and agricultural risk report.

Proposed classes:

- `WeatherRecord`
- `WeatherDataset`
- `WeatherAnalyzer`
- `WeatherIndex`
- `TriggerEngine`
- `RiskProfile`
- `RiskDecisionTree`
- `RiskTreeNode`
- `YieldRecord`

OOP concepts to demonstrate:

- Encapsulation of weather records.
- Abstraction through weather analysis functions.
- Composition between weather datasets and analysis objects.

DSA concepts:

- Arrays or `vector` for weather observations.
- Trees and recursion for risk classification and traversal.
- Sorting weather records by date and district.
- Searching and filtering weather records.

Your final deliverable: A working weather analysis and trigger detection module that returns calculated weather indicators and trigger results.

## Member 3 — Payout, Transactions, Reports & Integration

Main responsibility: Financial processing and complete application

Your tasks:

1. Receive trigger results from Member 2.
2. Calculate drought and heat payouts according to policy terms.
3. Apply the agreed sum-insured limits.
4. Prevent duplicate payout processing.
5. Maintain transaction and payout history.
6. Calculate total collected premiums.
7. Calculate total payouts.
8. Calculate the insurance loss ratio.
9. Generate financial performance reports.
10. Compare weather triggers with historical wheat yields to analyse basis risk.
11. Integrate all three members' modules into one application.
12. Coordinate the main menu and application workflow.

Proposed classes:

- `Payout`
- `PayoutRequest`
- `PayoutManager`
- `Transaction`
- `TransactionNode`
- `TransactionHistory`
- `PerformanceReport`
- `BasisRiskAnalyzer`
- `FileHandler`
- `ApplicationController`

OOP concepts to demonstrate:

- Encapsulation of financial records.
- Composition in payout and report management.
- Constructors and destructors for transaction and node management.
- Abstraction through payout and report functions.

DSA concepts:

- `queue` for pending payout requests.
- Singly Linked List for transaction history.
- `map` for duplicate transaction checks.
- Sorting for financial comparisons.

Linked-list requirement: Use `TransactionNode` with a `next` pointer only, managed by `TransactionHistory`. Do not use a doubly linked list.

Your final deliverable: A working payout and reporting module, plus the integrated application connecting all members' work.

## 4. Common rules — All members must follow

These rules are compulsory to avoid integration problems.

| Area               | Agreed guideline                      |
| ------------------ | ------------------------------------- |
| Language           | C++                                   |
| Application        | One console-based application         |
| Namespace          | `aasra`                               |
| Class names        | PascalCase, e.g. `Farmer`             |
| Function names     | camelCase, e.g. `registerFarmer()`    |
| Private attributes | Trailing underscore, e.g. `farmerId_` |
| Constants          | UPPER_SNAKE_CASE                      |
| Data storage       | CSV files                             |
| Currency           | PKR                                   |
| Rainfall           | Millimetres (mm)                      |
| Temperature        | Celsius (°C)                          |
| Area               | Acres                                 |
| Date format        | YYYY-MM-DD                            |

### Shared project rules

1. All members must agree on shared class names, data types, function parameters and return types before coding.
2. Use the same district names everywhere: `Bahawalnagar`, `Bahawalpur`, `Rahim Yar Khan`.
3. Use the same crop name: `Wheat`.
4. Use the same peril names: `Drought`, `ExcessiveHeat`.
5. Do not create duplicate classes or functions in different modules.
6. Keep `.h` and `.cpp` files organised separately.
7. Every member must test their own module before integration.
8. Never use fabricated weather or yield observations as actual historical data.
9. Document assumptions, thresholds and formulas.
10. Every member must understand and explain their own OOP and DSA implementations during the project demonstration.

## 5. How the three modules will connect

Member 1

Farmer registration, policy creation and premium quote

Member 2

Weather analysis, risk assessment and trigger results

Member 3

Payout processing, transaction history and reports

Integrated Kisaan Aasra Application

One main menu · Shared CSV storage · Connected modules

## 6. Before starting coding

Each member must first submit these items to the team:

- Final list of classes.
- Attributes and data types for each class.
- Function names, parameters and return types.
- Header files (`.h`) containing agreed interfaces.
- DSA concepts they will implement.
- A short explanation of how their module connects to the others.

Important: Do not start independent coding until the team has approved the shared interfaces. This will prevent incompatible function names, data types and class structures.

The project must demonstrate the required OOP and DSA topics from the proposal, including maps, stacks, queues, linked lists, trees, recursion, sorting, searching and Big O analysis.&#x20;

Project_Proposal.pdf



Recommended working order: Agree on interfaces → prepare data → develop modules independently → test each module → integrate → test the complete farmer-to-payout workflow.