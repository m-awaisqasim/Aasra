# Kisaan Aasra. Complete project explanation

PROJECT MASTER GUIDE · CONCEPT, RESEARCH, INSURANCE, FINANCIAL MODEL, OOP, DSA AND IMPLEMENTATION

[Rising temperature: Agri dept issues advisory to protect wheat crop - Pakistan - Business Recorder](https://images.openai.com/static-rsc-4/osP16JQ8Y97WVCgKBlRotHHbCYlivwoXGsb484B9YzctRQDdczDhsJWIdSZzlNhX_cs9JCOP33fmc8gLTKaKMFlrjxSKlj44rj1xMh6CeKLNRKnou6sECw0R1zGFsekKxsVlx_gkUuEkOE5hu7qZ4TvHsLEZUlnUAhdpc7q0O1E?purpose=inline)

[File:Wheat Crop, E Canal Rd, Faisalabad, Pakistan - panoramio.jpg - Wikimedia Commons](https://images.openai.com/static-rsc-4/KU6-Za-n6mnhQMXh5nqPWzhG0rMjKbyxEI1-2VWNRObUSf38JfjzOQj8Wy4LKiP69ZU8M-HoUcrqN_Ouy2VM17bzpPLJtaJ8qYvkYJCtD8H4iyyr1QVM90BLIdL6n9vasU-O-W5zXLFrryYCOc2X_uu7Or7D1zmrNAIa9i2WQOs?purpose=inline)

[Pakistan's Farmers Group Calls Upon Army to Address Food & Fertilizer Crises](https://images.openai.com/static-rsc-4/2PkrVdfrlpM2KPxIyEX6vtjMFmuRx4vQeAr9deCr1V_sOcSolauFVjNxFAqw0G59sH03J1YjjcoQlertzlPyR6lvluKGqEuQ3phD1Q1CL24oaUUaD0d8p5PTq6jb-VqhyjPi1x2tYerh9HbtxWcK3KJEGCEGuBTiGJ2oYcB1paM?purpose=inline)

9

Let's rebuild the entire project from the ground up.

I want you to understand it well enough that you can:

- Explain the idea confidently to your teacher.
- Explain why the project is relevant to Pakistan.
- Understand how parametric insurance works.
- Explain where the weather data comes from.
- Understand every financial formula.
- Explain what each of the four modules does.
- Justify the OOP and DSA concepts.
- Understand how the modules connect.
- Answer technical, financial and conceptual questions during your demo.

We will treat this as the master reference for the project.

# PART 1. Understanding the project

## 1. What exactly are we building?

Kisaan Aasra is a C++-based parametric crop insurance simulation platform for wheat farmers in South Punjab.

It uses historical weather and agricultural data to model the financial risks faced by wheat farmers.

The application will allow us to:

1. Register farmers and record their agricultural information.
2. Analyse historical rainfall and temperature in their districts.
3. Assess drought and excessive-heat risks.
4. Generate indicative crop insurance premiums.
5. Check whether predefined weather conditions trigger insurance payouts.
6. Calculate how much a farmer should receive.
7. Generate reports showing the financial performance of insurance policies.

In simple terms:

We are building a system that answers six questions:

| Question                                   | What the system does                        |
| ------------------------------------------ | ------------------------------------------- |
| Who is the farmer?                         | Registers the farmer and their crop details |
| What is the agricultural risk?             | Analyses historical weather patterns        |
| What insurance can they get?               | Creates drought and heat coverage options   |
| How much should they pay?                  | Estimates an insurance premium              |
| When should they receive money?            | Detects predefined weather triggers         |
| Is the insurance model financially viable? | Analyses premiums, payouts and losses       |

The central idea is to connect weather data, agriculture and financial risk management through an OOP-based C++ application.

## 2. Why did we choose this idea?

Let's understand the actual problem first.

Pakistan's agricultural sector is exposed to several climate-related risks. Wheat production can be affected by:

- Insufficient rainfall.
- Excessive temperatures.
- Heat exposure during sensitive crop stages.
- Unpredictable weather patterns.
- Other factors such as irrigation, pests, fertiliser availability and farming practices.

Consider a hypothetical farmer in Bahawalpur.

He cultivates 10 acres of wheat. His income depends heavily on the crop's production.

Now imagine that during an important stage of the growing season, temperatures become unusually high.

The crop suffers. Production falls. The farmer earns less than expected.

The problem is not limited to the physical damage. The farmer also has financial obligations:

- Seeds and fertilisers.
- Irrigation costs.
- Labour expenses.
- Equipment expenses.
- Loans or other liabilities.

A bad agricultural season can therefore create a financial problem that continues beyond the harvest.

### Where does insurance come in?

Insurance is designed to transfer some of the financial risk from an individual to an insurer.

A farmer pays a premium. In return, the insurer agrees to provide compensation when specified conditions are met.

However, traditional crop insurance can involve:

- Physical crop inspections.
- Damage assessments.
- Verification procedures.
- Administrative costs.
- Delays in settlement.

This creates an opportunity to explore a different approach.

What if a farmer's insurance payout could be calculated using measurable weather conditions instead of inspecting every individual field?

That is the problem our project addresses.

# PART 2. Understanding parametric insurance

## 3. What is parametric insurance?

This is the most important concept in our project.

Parametric insurance is an insurance arrangement in which a payout is determined by a predefined measurable parameter or index.

In our case, the parameters will be:

- Rainfall.
- Temperature.

The insurance contract establishes conditions in advance.

If the measured weather conditions meet those conditions, the system calculates the payout according to the agreed formula.

The key distinction:

| Traditional crop insurance                               | Parametric crop insurance                                 |
| -------------------------------------------------------- | --------------------------------------------------------- |
| Often requires crop damage assessment                    | Uses predefined measurable weather indicators             |
| May require field inspections                            | Can calculate payouts from weather data                   |
| Compensation depends on assessed damage and policy terms | Compensation depends on the agreed index and policy terms |
| Verification can be time-consuming                       | Can reduce the need for individual damage verification    |

Parametric insurance does not necessarily mean that every payout is immediate or completely automatic in a real commercial setting. Data validation, contract conditions and payment administration still matter.

## 4. A simple example

Suppose a farmer purchases drought insurance.

The policy establishes the following hypothetical conditions:

- Expected rainfall benchmark: 100 mm.
- Severe drought threshold: 40 mm.
- Sum insured: PKR 100,000.

These are illustrative numbers, not verified agricultural thresholds.

At the end of the defined coverage period, the weather dataset records only 60 mm of rainfall.

The rainfall has fallen below the benchmark.

The policy calculates compensation based on the shortfall.

The farmer does not need to prove that their individual field suffered a particular percentage of crop damage for the parametric formula to operate.

This is the core mechanism of Kisaan Aasra.

## 5. What are weather triggers?

A trigger is a predefined weather condition that activates a payout calculation.

We will initially implement two types.

[Using the CI‑340 Handheld Photosynthesis System for Drought Stress Trials in Wheat - CID Bio-Science](https://images.openai.com/static-rsc-4/fPxo-FvsychUumSz_KnScjXgSVEEnivhIga_LK-w4_Pow_EEU95fAlqC-G4unNbKEyne_bzkkBY9b4QAZZ8KJTGhpGWtDsSi_61FVHnCPvYFuv0tVylw_TvQSSdwJhXSPnCpy8WCg_NVcTAcHA1PncaKDN4Na1Q7dPDzr0ur9vQ?purpose=inline)

Trigger 1. Drought

Measures insufficient rainfall during a specified period of the wheat growing season.

Relevant indicators:

- Total rainfall.
- Consecutive dry days.
- Rainfall during important crop stages.

[How again Wheat Crisis create in Pakistan|| 2025](https://images.openai.com/static-rsc-4/wqNso5nQmSryPVWFRpRbizeAOHRz7Sy44QoauUGdX_0i_-0LneF8ZBFlRcwsZzXzzINJy6jJYeJoSPCIoy2hCfJTDb6mybuBPx0fNLRCWI1yelnGyKhj4n-oq2lrN5oae6AHI6sxX4JrYWJVgQcogeQPHG2ON7Xyy2Z7qHfBIu8?purpose=inline)

Trigger 2. Excessive heat

Measures unusually high temperatures during a specified period.

Relevant indicators:

- Number of days above a temperature threshold.
- Cumulative heat exposure.
- Heat exposure during important crop stages.

We are deliberately starting with two perils rather than attempting to cover every agricultural risk.

This makes the project manageable and gives us enough depth to build meaningful insurance calculations.

# PART 3. Project scope and boundaries

## 6. Where will the application operate?

Our initial geographical scope is three districts in South Punjab.

[USF | Universal Service Fund Pakistan](https://images.openai.com/static-rsc-4/bxLSkQv-up6buM3Dm0LZDY7CXEdKTbLRFv8xoCoY9XXHFQro9PcAvskiX6qrrfjID87Drq1Hj9uQvUV6b1tGFIbDcpJv9yi5iubU-8DFF4szCBUEFPOdaJqcBxtaSVqW4WXDELbOTLvN6-2d0Ga0sb9f4YS62V0fwUGONEUXHHw?purpose=inline)

[usf.org.pk](https://usf.org.pk/programs/projects/bahawalpur?utm_source=chatgpt.com)

1. Bahawalnagar.
2. Bahawalpur.
3. Rahim Yar Khan.

Why these districts?

They provide a focused regional setting for analysing wheat agriculture and weather-related risks.

We can compare differences in rainfall and temperature across the three locations without making the project unnecessarily large.

Our crop will initially be wheat only.

Our two insured weather perils will be drought and excessive heat.

### What is included?

| Included                        | Not included in initial scope |
| ------------------------------- | ----------------------------- |
| Wheat crop                      | Multiple crop categories      |
| Three South Punjab districts    | Nationwide coverage           |
| Historical weather analysis     | Live weather monitoring       |
| Drought insurance               | Flood insurance               |
| Heat insurance                  | Pest and disease insurance    |
| Indicative premium calculations | Commercial insurance pricing  |
| Simulated payouts               | Real money transfers          |
| Historical policy analysis      | Actual insurance underwriting |

This boundary is important. We want to deliver a complete, working prototype rather than an unfinished system with too many features.

## 7. What will our application actually look like?

We will initially build a C++ console-based application.

It could have a main menu similar to this:

```
========================================
             KISAAN AASRA
      Parametric Crop Insurance System
========================================

1. Farmer Management
2. Agricultural Risk Assessment
3. Insurance Policy Management
4. Premium Calculation
5. Weather Intelligence
6. Trigger Detection
7. Payout Management
8. Insurance Performance Reports
9. Policy Comparison Simulator
10. Exit

Enter your choice:
```

A user could select an option, enter the required information and receive a calculated result.

We are not required to build a mobile app or website. The main objective is to demonstrate the complete application logic in C++.

# PART 4. Data. The foundation of the project

## 8. Why do we need historical data?

Our application cannot intelligently calculate agricultural risk if it does not know what the weather was like in previous years.

We need actual historical observations.

For example, suppose we want to calculate drought risk in Bahawalpur.

We need to know:

- How much rainfall was recorded in previous years?
- How did rainfall vary between years?
- Which growing seasons experienced unusually low rainfall?
- How frequently did extended dry spells occur?
- How did temperatures behave during the wheat season?

The same applies to heat risk.

We will use historical data to understand normal conditions, identify unusual conditions and estimate how frequently our insurance triggers would have activated.

## 9. The datasets we need

There are two main categories of data.

A. Weather data

[Climate reanalysis | Copernicus](https://images.openai.com/static-rsc-4/9WlPG_fDPJ2fKSo6Xkz1e19zknaQOw37vyzcNJMRNmMzvX0suuG-DVC3GTm9CMA1hE9k7gBMBik2u-6IxUkJsl4YnpNtH71OxQDG92A0M4Du1prMTGH73Woc6H3900p5NXTpjS1u-X4Upqh0Y3b03lMtKH8m4BMl8-FxSGf4K-c?purpose=inline)

ERA5-Land

Our proposed primary source for historical temperature and precipitation.

- Developed through the Copernicus Climate Change Service.
- Historical coverage from 1950 onwards.
- Approximately 9 km spatial resolution.
- Provides gridded reanalysis data.

[CHIRPS: Climate Hazards InfraRed Precipitation with Station data (Version 3) | Climate Data Guide](https://images.openai.com/static-rsc-4/azMUnHyXlVC94CIUKzNPoZxhTp27UcXNZBlJvTsUa8II6lDZzrAfJaPI92SmdFQcvbMyDQfXlgxNGy7ZVKrmtnv0UjRtUTIIMY9ExGeh0Fw1A3dMnF9KSJkKXkN9tLyfx3CLit5YPthqovVJzyXvndmMhF7GiH9NNghFQHOB42Q?purpose=inline)

CHIRPS

An additional source for rainfall data.

- Historical rainfall data from 1981 onwards.
- Approximately 0.05-degree spatial resolution.
- Useful for cross-checking rainfall patterns.

[Automatic weather station installed in Karachi](https://images.openai.com/static-rsc-4/Av_-jfhxSUIuE7uoH6k_imfT6YnYBmMX4jS4MT7LFNcaGq7_Ildt6R8Dm_i3qLAHa1shsmKOcsYi-_MxJ65JhDGm9mEIIoNTnXzGdyphLhFs4Ye0CHscOCHzRiRWE2HVA-OlDsA-gIg-n8K9W3yySo2u3-gciEm-FDW9cC4XC1Q?purpose=inline)

Pakistan Meteorological Department (PMD)

Potential source for official weather station observations.

We will investigate whether suitable historical station data can be obtained for our districts.

B. Agricultural data

[Future’s Past: Wheat and Prosperity in Pakistan - South Asia @ LSE](https://images.openai.com/static-rsc-4/UG2bP8ap_IYwsFbEAuWKumLUpHnyB-47vtLqp69gMPRHwqK115ozJHweZ4iKyse58mlKQa8ovqwwnXiBdf30F1HXyW24Y4MEoI7vHXR7cKxDGgJHyVudQ72RhRSSvN78fw3oT-KEScQfB8KCwz1J6CkbDBn-9aUXRysUD65lha8?purpose=inline)

Punjab Agriculture Department

District-wise wheat yield and production records.

[South Asia - Crop Production Maps](https://images.openai.com/static-rsc-4/yQK1GJRqc2OJX0253GGB-XmZcqmydkkD633PH6auFZyupOKIq0c0F_YGhA_6g2vgdal1F9QG0jgCYekjzHaAeKhVPFPESVhMlcKOFQjs9gV7OWuzOwLdNoPhVZ6QGcA8M_Ypv98b9g3jXWnK97nb_SXURM_C2HdzGCleNShv86c?purpose=inline)

Pakistan Bureau of Statistics (PBS)

Agricultural area, production and related statistics.

[Wheat Growth Stages: Boost Yield with Timely Management | Dr. Basu Choudhary posted on the topic | LinkedIn](https://images.openai.com/static-rsc-4/Ay1yR13teobBmHWrS0t3Y6PaJWX1j32uhdI2bxKEs5ShYceCI1qcIwBEmUZmbJfIOnhuQi_3KbSs6PAFBnrkxip3HsH20k5g6ZqNN3jDwaaRy-JI6g3AZboxgwD1DAOV9DQ3Bi8PmRG9nR-rDN6Hr7EOuyOhu9fkLQGrDxYIo90?purpose=inline)

Crop calendar and agricultural research

Information about wheat planting, growth stages and harvesting periods.

These are proposed sources, not a guarantee that every required dataset is publicly downloadable in a ready-to-use format.

## 10. What exactly will we collect?

Our weather dataset should ideally contain:

| Field               | Meaning                                 |
| ------------------- | --------------------------------------- |
| Date                | Observation date                        |
| District            | Geographic location                     |
| Rainfall            | Daily precipitation in mm               |
| Minimum temperature | Daily minimum temperature               |
| Maximum temperature | Daily maximum temperature               |
| Average temperature | Daily average temperature, if available |
| Data source         | ERA5-Land, CHIRPS or PMD                |

An illustrative CSV structure:

```
date,district,rainfall_mm,tmin,tmax
2020-01-01,Bahawalpur,2.4,9.2,23.1
2020-01-02,Bahawalpur,0.0,10.1,24.5
2020-01-03,Bahawalpur,0.0,11.0,26.2
```

These rows are examples of the format, not actual historical observations.

Our agricultural dataset should contain:

| Field            | Meaning                      |
| ---------------- | ---------------------------- |
| Year             | Crop season                  |
| District         | District name                |
| Wheat area       | Area under wheat cultivation |
| Wheat production | Total wheat production       |
| Wheat yield      | Production per unit of area  |
| Source           | Official dataset reference   |

## 11. How will we use the data?

Let's take one weather record.

```
Date: 15 January 2022
District: Bahawalpur
Rainfall: 0 mm
Maximum temperature: 28°C
```

On its own, this observation tells us very little.

But imagine we have thousands of daily observations covering 20 years.

We can calculate:

- Total seasonal rainfall.
- Average seasonal temperature.
- Longest consecutive dry spell.
- Number of days above a selected temperature threshold.
- Heat exposure during critical crop stages.
- Differences between districts.
- Frequency of extreme weather conditions.

This is where the data becomes useful.

### Important distinction: weather data versus crop damage

We must understand one limitation.

A weather dataset tells us what the weather conditions were. It does not directly tell us how much damage an individual farmer experienced.

For example, two farmers in Bahawalpur may experience the same heat conditions, but:

- One has access to reliable irrigation.
- The other depends heavily on rainfall.

Their crop outcomes may be different.

This brings us to one of the most important limitations of parametric insurance.

# PART 5. Agricultural risk and basis risk

## 12. What is agricultural risk profiling?

Agricultural risk profiling means estimating the exposure of a farmer's crop to weather-related risks.

For example:

A farmer has 10 acres of wheat in Bahawalnagar.

Our application examines historical weather patterns for the relevant district and crop season.

It could generate a profile like this:

```
AGRICULTURAL RISK PROFILE

District: Bahawalnagar
Crop: Wheat
Cultivated Area: 10 Acres

Historical Rainfall Risk: Moderate
Drought Exposure: High
Heat Exposure: Moderate

Assessment Period: 2001-2025
```

This is an illustrative report. Actual risk categories will only be assigned after we calculate them using the collected data and documented methodology.

The farmer profile will not necessarily predict the farmer's exact crop loss. It will describe the historical weather-related exposure associated with the selected location and season.

## 13. What is basis risk?

Basis risk is a major issue in parametric insurance.

It refers to the mismatch between the actual loss suffered by the insured person and the payout generated by the predefined index.

There are two important possibilities.

Case 1. No payout despite crop loss

Farmer suffers a loss, but the trigger is not activated.

For example:

- A farmer's crop is damaged due to localised heat stress.
- The weather grid or selected station does not record the required threshold.
- The policy does not generate a payout.

The farmer suffers a loss but receives no compensation under the index.

Case 2. Payout without equivalent crop loss

The trigger activates, but the farmer's crop is not significantly damaged.

For example:

- The recorded rainfall is below the policy threshold.
- The farmer has sufficient irrigation.
- The crop performs relatively well.
- The insurance system still calculates a payout.

The index activates even though the farmer's actual loss may be limited.

Why is this important?

Because an insurance product should not only be financially functional. It should also be useful to the people it is intended to protect.

### How will we study basis risk?

We will compare:

1. Historical weather indicators.
2. Historical wheat yield patterns.
3. Insurance trigger outcomes.
4. Calculated payouts.

If unusually adverse weather coincides with lower district-level yields, it can provide supporting evidence that our index captures some agricultural risk.

However, this is not proof of individual farmer damage.

Yield is also affected by irrigation, fertiliser, seed quality, farming practices, pests and other variables.

Our report must clearly acknowledge these limitations.

# PART 6. Designing the insurance product

## 14. What is a policy?

An insurance policy defines the terms under which the farmer receives coverage.

In Kisaan Aasra, each policy should contain information such as:

| Policy field      | Example           |
| ----------------- | ----------------- |
| Policy ID         | KA1001            |
| Farmer ID         | F001              |
| Crop              | Wheat             |
| District          | Bahawalpur        |
| Cultivated area   | 10 acres          |
| Coverage type     | Drought           |
| Sum insured       | PKR 100,000       |
| Coverage start    | Defined date      |
| Coverage end      | Defined date      |
| Weather index     | Seasonal rainfall |
| Trigger threshold | Research-based    |
| Premium           | Calculated amount |
| Policy status     | Active / Expired  |

The values above are illustrative.

The application should support two policy types.

## 15. Drought insurance policy

This policy protects against insufficient rainfall according to a predefined weather index.

We need three important concepts.

- Strike threshold: The rainfall level below which a payout begins.
- Exit threshold: The rainfall level at which the maximum drought payout is reached.
- Actual rainfall: The rainfall measured during the policy's coverage period.

For example, a policy might define:

- Strike rainfall = 100 mm.
- Exit rainfall = 40 mm.

These numbers are only to explain the mechanism. They are not our final thresholds.

The lower the rainfall, the higher the payout, within the policy limit.

## 16. Excessive-heat insurance policy

This policy protects against excessive heat exposure.

We need to define:

- A temperature threshold.
- The relevant measurement period.
- The number of days above that threshold.
- The exit point for maximum compensation.

For example, the policy may count days when maximum temperature exceeds a specified threshold during a sensitive crop growth stage.

The number of qualifying days determines the payout.

Again, actual thresholds must be supported by agronomic evidence.

## 17. Why does the crop calendar matter?

Wheat does not have the same sensitivity to weather throughout its entire growing season.

Different stages have different agricultural requirements.

[Growing Wheat: Optimal Conditions, Timing, & Techniques](https://images.openai.com/static-rsc-4/FbfNHCyKM81YP21AZ3cd1GsaBQ6q-Tvq_jNLz1hscv4CSZl1ABi0z-SjCtQQUh8j474PLd0HgsDSKv7seI2St63VdqZzYlaD3FCG961A2trqVMwT39LBP5rN0_EqPosMvG8kfQLOWFEfW6SvHzsuAfagVpUNzC-TjuQvpsGTA0c?purpose=inline)

[eos.com](https://eos.com/blog/growing-wheat/?utm_source=chatgpt.com)

A simplified growing cycle includes:

1. Germination.
2. Tillering.
3. Stem elongation.
4. Booting.
5. Flowering.
6. Grain filling.
7. Maturity and harvesting.

The same weather condition may have different implications depending on the stage of growth.

For example, excessive heat during a sensitive reproductive or grain-filling period can be more consequential than the same temperature outside that period.

Therefore, we should not simply analyse the entire year.

We should identify the wheat growing season and, where data permits, analyse specific crop stages.

This makes our insurance model more meaningful.

# PART 7. Financial model. How the money works

This is the part that connects the agricultural problem to Financial Technology.

We need to understand how an insurance company determines:

- How much coverage to provide.
- How much premium to charge.
- How much compensation to pay.
- Whether the insurance product is financially sustainable.

## 18. What is sum insured?

The sum insured is the maximum amount of coverage provided under a policy.

Suppose:

- Farmer cultivates 10 acres.
- Insurance coverage is PKR 10,000 per acre.

Then:

\\[ S=10\times10,000=PKR\ 100,000 \\]

Here, \\(S\\) represents the sum insured.

This is the maximum amount payable under the policy, subject to its terms.

It is not automatically equal to the farmer's actual crop value.

## 19. How do we calculate a drought payout?

Our proposed drought payout formula is:

\\[ P_d=S\times\min\left(1,\max\left(0,\frac{R_s-R}{R_s-R_e}\right)\right) \\]

Where:

| Symbol    | Meaning                   |
| --------- | ------------------------- |
| \\(P_d\\) | Drought payout            |
| \\(S\\)   | Sum insured               |
| \\(R_s\\) | Rainfall strike threshold |
| \\(R_e\\) | Rainfall exit threshold   |
| \\(R\\)   | Actual recorded rainfall  |

Let's understand it through an example.

Suppose:

- Sum insured = PKR 100,000.
- Strike rainfall = 100 mm.
- Exit rainfall = 40 mm.
- Actual rainfall = 70 mm.

Substitute the values:

\\[ P_d=100,000\times\frac{100-70}{100-40} \\]

\\[ P_d=100,000\times\frac{30}{60} \\]

\\[ \boxed{P_d=PKR\ 50,000} \\]

The farmer receives 50% of the sum insured under this illustrative policy.

### What happens in different situations?

| Actual rainfall | Payout      |
| --------------- | ----------- |
| 120 mm          | PKR 0       |
| 100 mm          | PKR 0       |
| 70 mm           | PKR 50,000  |
| 40 mm           | PKR 100,000 |
| 20 mm           | PKR 100,000 |

Why is the payout capped?

Because rainfall below the exit threshold should not generate more than the maximum insured amount.

The `min` and `max` functions enforce these limits.

## 20. How do we calculate a heat payout?

Our proposed heat payout formula is:

\\[ P_h=S\times\min\left(1,\max\left(0,\frac{H-H_s}{H_e-H_s}\right)\right) \\]

Where:

| Symbol    | Meaning                     |
| --------- | --------------------------- |
| \\(P_h\\) | Heat payout                 |
| \\(S\\)   | Sum insured                 |
| \\(H\\)   | Actual qualifying heat days |
| \\(H_s\\) | Heat-day strike threshold   |
| \\(H_e\\) | Heat-day exit threshold     |

Suppose:

- Sum insured = PKR 100,000.
- Strike = 3 qualifying heat days.
- Exit = 9 qualifying heat days.
- Actual = 6 qualifying heat days.

Then:

\\[ P_h=100,000\times\frac{6-3}{9-3} \\]

\\[ P_h=100,000\times\frac{3}{6} \\]

\\[ \boxed{P_h=PKR\ 50,000} \\]

The farmer receives 50% of the sum insured.

These are illustrative policy parameters. Our final model must establish the appropriate temperature threshold and qualifying period using evidence.

## 21. What if both drought and heat occur?

Suppose the farmer has both types of coverage.

- Drought payout = PKR 50,000.
- Heat payout = PKR 70,000.
- Sum insured = PKR 100,000.

We cannot simply pay PKR 120,000 if the policy has a combined maximum coverage limit of PKR 100,000.

We can apply:

\\[ P\_{\text{total}}=\min(S,P_d+P_h) \\]

\\[ P\_{\text{total}}=\min(100,000,50,000+70,000) \\]

\\[ \boxed{P\_{\text{total}}=PKR\ 100,000} \\]

An important design decision remains: should both policies have separate limits, or should the farmer have one combined limit?

For our initial model, we will document a combined cap at the sum insured. If we later support independent policies with independent coverage limits, the calculation will need to reflect that structure.

## 22. How do we calculate the insurance premium?

This is probably the most important financial calculation in the application.

An insurer needs to charge enough premium to cover expected payouts and additional expenses.

We will initially use the historical loss-cost pricing method.

The logic is simple.

Instead of guessing how risky a policy is, we replay the same policy against historical weather conditions and calculate how much it would have paid in previous seasons.

Imagine we have 10 years of historical data.

We apply our drought policy to each year.

| Year  | Hypothetical payout |
| ----- | ------------------- |
| 2015  | PKR 0               |
| 2016  | PKR 20,000          |
| 2017  | PKR 0               |
| 2018  | PKR 50,000          |
| 2019  | PKR 30,000          |
| 2020  | PKR 0               |
| 2021  | PKR 40,000          |
| 2022  | PKR 0               |
| 2023  | PKR 60,000          |
| 2024  | PKR 0               |
| Total | PKR 200,000         |

Average annual historical payout:

\\[ \frac{200,000}{10}=PKR\ 20,000 \\]

Assume the sum insured is PKR 100,000.

Our pure premium rate becomes:

\\[ \text{Pure Premium Rate}= \frac{\text{Average Historical Payout}}{\text{Sum Insured}} \\]

\\[ =\frac{20,000}{100,000} \\]

\\[ \boxed{20\\%} \\]

Pure premium:

\\[ 100,000\times20\\%=PKR\ 20,000 \\]

This means the historical average expected payout is PKR 20,000 per year for this illustrative policy.

Important: This example uses hypothetical payouts. Actual calculations will be generated from our historical weather data and final policy terms.

## 23. Pure premium versus gross premium

The pure premium does not include the insurer's other costs.

An insurance company may also need to cover:

- Administrative expenses.
- Distribution commissions.
- Risk margin.
- Profit margin.

Our simplified gross premium formula is:

\\[ \text{Gross Premium}= \frac{\text{Pure Premium}}{1-e-c-m} \\]

Where:

- \\(e\\) = expense loading.
- \\(c\\) = commission loading.
- \\(m\\) = risk/profit margin.

Suppose:

- Pure premium = PKR 20,000.
- Expenses = 10%.
- Commission = 5%.
- Risk/profit margin = 5%.

Then:

\\[ \text{Gross Premium}= \frac{20,000}{1-0.10-0.05-0.05} \\]

\\[ =\frac{20,000}{0.80} \\]

\\[ \boxed{PKR\ 25,000} \\]

The gross premium is PKR 25,000.

This loading method is a simplified model for our prototype, not a universal insurance pricing formula. We will clearly label the expense and margin assumptions.

## 24. What is a loss ratio?

The loss ratio helps an insurer understand how much of its premium income is being used to pay insurance claims.

\\[ \text{Loss Ratio}= \frac{\text{Total Payouts}}{\text{Total Premiums}}\times100 \\]

Suppose an insurer collects:

- Total premiums = PKR 1,000,000.
- Total payouts = PKR 700,000.

Then:

\\[ \text{Loss Ratio}= \frac{700,000}{1,000,000}\times100 \\]

\\[ \boxed{70\\%} \\]

This means 70% of the premium income was paid out as insurance compensation.

A lower loss ratio is not automatically better. It could mean the product is profitable, but it could also indicate that the insurance is providing limited value to farmers.

A very high loss ratio may indicate that premiums are insufficient to cover payouts and expenses.

This is why we need to analyse both financial sustainability and farmer protection.

## 25. Historical calibration and back-testing

We must avoid testing a policy only on the same data that we used to design it.

Otherwise, we risk creating a policy that looks good historically but performs poorly on unseen seasons.

Our proposed approach:

Illustrative historical split

2001-2018

Calibration period

2019-2025

Back-test period

The dates are provisional and depend on actual data coverage. We should use complete and consistent seasons, not force these exact boundaries.

Calibration: We use historical data to establish and refine policy parameters.

Back-testing: We apply the resulting policy to a separate historical period to evaluate how it performs.

We can then compare:

- Trigger frequency.
- Average payout.
- Total payout.
- Pure premium.
- Loss ratio.
- Basis-risk indicators.

This is a much more credible approach than selecting arbitrary thresholds and showing a few attractive results.

# PART 8. The four modules. How the application is divided

We have four members, so we will build four connected modules.

Each module has its own responsibilities, classes and outputs.

## 26. Module 1. Farmer and Agricultural Risk Profiling

Member 1

[A hardworking Pakistani Indian farmer wearing traditional white clothing and a turban examines the wheat crop in a lush green field.](https://images.openai.com/static-rsc-4/Sb0em-HthijdB6nwogpVUCjheFC_P4pEtzKJJy7LaUdHbLuitJAgdQp-YWJYQHBgJskxDCrTkrAZ9JKkgWR8vrcOtpsz033uG8b4vpA8BBF7dL29w6VJaowSBihmxAua4NkeFLj9ciXFZChON4aZIE3eh4mawqC9gXN4-6xwWl1PXuNlhCay8mY216sNX430?purpose=inline)

### Purpose

This module manages farmer information and assesses the agricultural risk associated with their location and crop.

### What will it do?

1. Register farmers.
2. Assign unique farmer IDs.
3. Record their district.
4. Record crop type.
5. Record cultivated acreage.
6. Retrieve district weather information.
7. Generate an agricultural risk profile.

### Example

A farmer is registered:

```
Farmer ID: F001
Name: Ali Ahmed
District: Bahawalpur
Crop: Wheat
Area: 10 Acres
```

The module retrieves relevant historical information and generates a risk profile.

### Proposed classes

| Class       | Responsibility                      |
| ----------- | ----------------------------------- |
| Farmer      | Stores farmer information           |
| Crop        | Stores crop details                 |
| Location    | Stores district information         |
| YieldRecord | Stores historical yield information |
| RiskProfile | Stores agricultural risk assessment |

### OOP concepts

- Encapsulation: Keep farmer information protected.
- Composition: A farmer record can contain crop and location information.
- Constructors: Initialise farmer records.
- Abstraction: Expose simple operations to the main application.

### DSA concepts

- Maps for farmer ID lookup.
- Linked lists for maintaining farmer records, if appropriate.
- Sorting for ranking risk profiles.

### Output

A registered farmer and their agricultural risk profile.

## 27. Module 2. Insurance Policy and Premium Calculation

Member 2

[Un projet de caisse publique à nouveau rejeté en Suisse](https://images.openai.com/static-rsc-4/1oDeW_h8K6s599Cq30pz1rHfb6H1q96RjWH-UNxJPCS4VEEg4CHmt2xh_x6pGQc9ijainj_FGMZ8CfY67HIHCISHHNpql0-WexfvBtwmtYDKLTl8hKaOy_qJr9I8Lm6wroddjNJ37z0vtr96m4-p1YQ3MavhTc0sLT9ytkTRjyc?purpose=inline)

[tdg.ch](https://www.tdg.ch/un-projet-de-caisse-publique-a-nouveau-rejete-en-suisse-885102788408?utm_source=chatgpt.com)

### Purpose

This module manages insurance policies and calculates premiums.

### What will it do?

1. Create drought insurance policies.
2. Create excessive-heat insurance policies.
3. Define coverage periods.
4. Set the sum insured.
5. Store weather trigger thresholds.
6. Calculate pure premiums.
7. Calculate gross premiums.
8. Compare different insurance options.

### Proposed classes

| Class             | Responsibility                         |
| ----------------- | -------------------------------------- |
| InsurancePolicy   | Common policy attributes and interface |
| DroughtPolicy     | Drought-specific policy rules          |
| HeatPolicy        | Heat-specific policy rules             |
| PremiumCalculator | Calculates premiums                    |
| PricingStrategy   | Encapsulates the pricing method        |

### How inheritance works here

`InsurancePolicy` is the parent class.

`DroughtPolicy` and `HeatPolicy` inherit from it.

Both policies have common information:

- Policy ID.
- Farmer ID.
- Sum insured.
- Coverage period.

But their weather conditions are different.

For example:

```
class InsurancePolicy
{
protected:
    string policyID;
    double sumInsured;

public:
    virtual double calculatePayout() = 0;
    virtual ~InsurancePolicy() = default;
};
```

The two child classes implement their own payout logic.

```
class DroughtPolicy : public InsurancePolicy
{
public:
    double calculatePayout() override;
};
```

```
class HeatPolicy : public InsurancePolicy
{
public:
    double calculatePayout() override;
};
```

This is an example of inheritance and runtime polymorphism.

The exact function parameters and class relationships will be finalised during system design.

### Output

A policy record and an indicative insurance premium.

## 28. Module 3. Weather Intelligence and Trigger Engine

Member 3

[Frontiers | Optimum Planting Density Improves Resource Use Efficiency and Yield Stability of Rainfed Maize in Semiarid Climate](https://images.openai.com/static-rsc-4/EU1kJRzjse9kcbrX_VFKjOZQveM_59cHhOG-3yDDFk56CxWsbChd6nvRuHXQS-rOSrohnXXspBtm2_lP5mbSFHOQ7dOwaJj8SZ5RF_-5crWo3yIIwpwmEcvrt52m980ZI0jaWJnzXMMr1aIEihoXMZL81G2E4uz7vWSRUY-C3fk?purpose=inline)

[frontiersin.org](https://www.frontiersin.org/journals/plant-science/articles/10.3389/fpls.2021.752606/full?utm_source=chatgpt.com)

### Purpose

This module is the weather analysis engine of Kisaan Aasra.

It processes the historical weather data and determines whether the predefined insurance triggers have been activated.

### What will it do?

1. Load CSV weather records.
2. Filter observations by district and date.
3. Calculate seasonal rainfall.
4. Calculate consecutive dry spells.
5. Count qualifying heat days.
6. Analyse weather conditions during crop stages.
7. Detect drought triggers.
8. Detect heat triggers.
9. Simulate triggers across historical seasons.

### Proposed classes

| Class           | Responsibility                           |
| --------------- | ---------------------------------------- |
| WeatherRecord   | Stores an individual weather observation |
| WeatherDataset  | Manages weather observations             |
| WeatherAnalyzer | Calculates weather indicators            |
| WeatherIndex    | Represents a selected weather measure    |
| TriggerEngine   | Checks policy trigger conditions         |

### Example

Suppose the application receives a weather dataset containing daily rainfall.

The weather analyzer calculates total rainfall during the policy coverage period.

The trigger engine compares it with the policy's strike and exit thresholds.

It returns a result such as:

```
WEATHER TRIGGER REPORT

District: Bahawalpur
Season: 2024-25

Seasonal Rainfall: 65 mm
Strike Threshold: 100 mm
Exit Threshold: 40 mm

Drought Trigger: ACTIVATED
Payout Level: 58.33%
```

This is an illustrative example, not a result from actual weather data.

### OOP concepts

- Encapsulation: Manage weather records and calculations.
- Abstraction: Hide the underlying weather-processing logic.
- Composition: Weather datasets contain weather records.
- Polymorphism: Different weather indices can implement common analysis interfaces where useful.

### DSA concepts

- Arrays or vectors for weather observations.
- Sorting by date.
- Searching and filtering.
- Queues for processing weather records.
- Recursion or trees only where they support a real decision or traversal task.

### Output

A weather report and a trigger activation result.

## 29. Module 4. Payout and Insurance Analytics

Member 4

[Fraud Loss Forecasting Models Reshape Insurance Underwriting - AI CERTs News](https://images.openai.com/static-rsc-4/BYFtvpvz5340jvYtPSgccAA99yNPgXlos8joVJoPXPyxEE8bq-Yv9479uh_pLw74pVIvCsT0dd3sjKdnUH9khgHlzXu9SZkfD_vUBotWSRt_K57ieYJVkI2GNfcZhcuisa_UJWvSDnqkVxDlwZDUWLoqVmBvd_XU2XtpWcriic8?purpose=inline)

[aicerts.ai](https://www.aicerts.ai/news/fraud-loss-forecasting-models-reshape-insurance-underwriting/?utm_source=chatgpt.com)

### Purpose

This module calculates insurance payouts and analyses the financial performance of the system.

### What will it do?

1. Receive trigger results.
2. Calculate the payout.
3. Apply coverage limits.
4. Record payout transactions.
5. Prevent duplicate payouts.
6. Maintain payout history.
7. Calculate total premiums.
8. Calculate total payouts.
9. Calculate loss ratios.
10. Generate policy performance reports.
11. Analyse basis risk using available yield data.

### Proposed classes

| Class             | Responsibility                                       |
| ----------------- | ---------------------------------------------------- |
| Claim             | Stores payout-related records                        |
| Payout            | Calculates and stores payout information             |
| Transaction       | Maintains financial transaction history              |
| Insurer           | Maintains insurer-level financial information        |
| PerformanceReport | Generates financial reports                          |
| BasisRiskAnalyzer | Compares weather triggers with agricultural outcomes |

### Example report

```
INSURER PERFORMANCE REPORT

Total Policies: 150
Total Premiums: PKR 2,500,000
Total Payouts: PKR 1,600,000

Loss Ratio: 64%

Remaining Premium Income:
PKR 900,000
```

These are hypothetical figures.

The remaining premium income is not automatically profit. Operating expenses, commissions, reserves and other costs still need to be considered.

### OOP concepts

- Encapsulation: Protect payout and transaction information.
- Composition: Performance reports can use policy and transaction data.
- Constructors: Initialise transactions.
- Abstraction: Hide the details of report generation.

### DSA concepts

- Queues for pending payout processing.
- Maps for duplicate transaction checks.
- Linked lists for transaction history.
- Sorting for financial comparisons.

### Output

Payout statements, insurer reports and basis-risk analysis.

# PART 9. How all four modules connect

## 30. The overall system architecture

The four members are not building four separate applications.

They are building four components of one application.

MAIN APPLICATION

main.cpp · User menu · Module coordination

Module 1

Farmer and agricultural risk profiling

Module 2

Insurance policies and premium calculation

Module 3

Weather intelligence and trigger engine

Module 4

Payouts and insurance analytics

Shared data and storage layer

CSV datasets · Farmer records · Policy records · Transactions

A typical workflow:

1. Module 1 registers the farmer.
2. Module 3 analyses the relevant district's weather.
3. Module 2 creates the policy and calculates its premium.
4. Module 3 monitors the weather index for the policy period.
5. Module 4 receives the trigger result and calculates the payout.
6. Module 4 updates the financial records and generates reports.

### A very important development rule

Before coding independently, all four members must agree on:

- Class names.
- Attribute names and data types.
- Function names and parameters.
- Return values.
- CSV formats.
- Module interfaces.

For example, if Module 3 returns a drought payout percentage, Module 4 must know exactly how to receive and interpret that value.

We should define these interfaces before dividing the coding work.

# PART 10. OOP. How we demonstrate object-oriented programming

## 31. What is the role of OOP in Kisaan Aasra?

Our application contains many real-world entities:

- Farmers.
- Crops.
- Locations.
- Insurance policies.
- Weather records.
- Payouts.
- Transactions.
- Reports.

Instead of writing one large program with unrelated functions and variables, we organise the application into classes.

Each class represents an entity or a responsibility.

This is exactly where OOP becomes useful.

## 32. Classes and objects

A class is a blueprint. An object is an instance of that blueprint.

For example:

```
class Farmer
{
public:
    string name;
    string district;
    double acreage;
};
```

We can create an object:

```
Farmer f1;

f1.name = "Ali Ahmed";
f1.district = "Bahawalpur";
f1.acreage = 10;
```

Here:

- `Farmer` is the class.
- `f1` is the object.
- `name`, `district` and `acreage` are attributes.

Our application will contain many such classes.

## 33. Encapsulation

Encapsulation means keeping data and the functions that operate on that data together, while controlling access to internal information.

For example:

```
class Farmer
{
private:
    string name;
    double acreage;

public:
    void setName(string n)
    {
        name = n;
    }

    void setAcreage(double a)
    {
        if (a > 0)
            acreage = a;
    }

    string getName()
    {
        return name;
    }
};
```

Why do we need this?

We do not want someone entering a negative cultivated area or directly modifying important farmer information without validation.

Encapsulation helps us control how data is accessed and changed.

## 34. Abstraction

Abstraction means exposing essential operations while hiding unnecessary implementation details.

For example, the main application should be able to request:

```
weatherAnalyzer.calculateSeasonalRainfall();
```

The main application does not need to know every detail of how the weather records are loaded, filtered and summed.

That complexity stays inside the relevant class.

The same principle applies to premium and payout calculations.

## 35. Inheritance

Inheritance allows a child class to reuse and extend the functionality of a parent class.

Our insurance system has two policy types.

Both share common attributes, so we can create a parent class:

```
class InsurancePolicy
{
protected:
    string policyID;
    double sumInsured;

public:
    virtual double calculatePayout() = 0;
    virtual ~InsurancePolicy() = default;
};
```

Then:

```
class DroughtPolicy : public InsurancePolicy
{
    // Drought-specific attributes and functions
};
```

```
class HeatPolicy : public InsurancePolicy
{
    // Heat-specific attributes and functions
};
```

This prevents us from repeating common policy information in every class.

## 36. Polymorphism

Polymorphism means that the same interface can produce different behaviour depending on the object.

For example:

```
InsurancePolicy* p1 = new DroughtPolicy();
InsurancePolicy* p2 = new HeatPolicy();

p1->calculatePayout();
p2->calculatePayout();
```

Both objects use the same function name.

But:

- The drought policy calculates its payout using rainfall.
- The heat policy calculates its payout using heat exposure.

The behaviour changes according to the object.

For our project, this is one of the strongest OOP demonstrations.

In production-quality code, we would also use smart pointers such as `unique_ptr` to manage dynamically allocated policy objects safely.

## 37. Constructors and destructors

A constructor initialises an object when it is created.

```
class Farmer
{
public:
    string name;
    double acreage;

    Farmer(string n, double a)
    {
        name = n;
        acreage = a;
    }
};
```

Usage:

```
Farmer f1("Ali Ahmed", 10);
```

A destructor runs when an object is destroyed.

```
~Farmer()
{
    cout << "Farmer object destroyed";
}
```

Destructors are particularly useful when a class manages resources such as dynamically allocated memory or file handles.

We should use constructors and destructors naturally, not insert them into every class without purpose.

## 38. Composition

Composition means that one object contains or owns other objects as part of its structure.

For example, a weather dataset contains weather records.

```
class WeatherDataset
{
private:
    vector<WeatherRecord> records;
};
```

A policy can also contain its coverage and trigger configuration.

Composition helps us model the relationships between different parts of the application.

## 39. Other useful OOP concepts

We can also demonstrate:

- Function overloading: Different versions of a function with different parameters.
- Operator overloading: For example, comparing two policy objects using a custom comparison operator, if it genuinely improves readability.
- Static members: Maintaining a shared count of registered farmers or created policies.
- File handling: Reading and writing farmer, policy and transaction records.
- Exception handling: Handling missing files, invalid data and calculation errors.

We should prioritise the concepts required by your course and implement them meaningfully.

# PART 11. DSA. How we demonstrate data structures and algorithms

## 40. Why do we need DSA?

Our application will process multiple farmers, policies, weather observations and transactions.

If we store and retrieve everything inefficiently, the application becomes harder to manage.

Data structures help organise information.

Algorithms help us process it.

The objective is not to insert every data structure into the code just for marks. Each one should have a clear purpose.

## 41. Arrays and vectors

Purpose: Store weather observations.

Imagine we have 365 daily rainfall observations for one growing season.

We can store them in an array or vector:

```
double rainfall[365];
```

We can calculate seasonal rainfall:

```
double total = 0;

for (int i = 0; i < 365; i++)
{
    total += rainfall[i];
}
```

Time complexity:

\\[ O(n) \\]

Because the loop processes every observation once.

For variable-length datasets, `vector` is generally more practical than a fixed-size array.

## 42. Linked lists

Purpose: Maintain a sequence of transaction or history records.

For example:

```
Transaction 1
      |
      v
Transaction 2
      |
      v
Transaction 3
      |
      v
NULL
```

Each node stores a transaction and a pointer to the next node.

This can demonstrate:

- Node creation.
- Insertion.
- Deletion.
- Traversal.
- Searching.

We should use a linked list if we want to demonstrate manual node management or linked-list operations. For ordinary transaction storage, a vector may be simpler and more efficient.

## 43. Stacks

Purpose: Undo recent operations.

Imagine a user accidentally changes a policy threshold.

We can maintain previous changes in a stack.

```
       Latest change
      ┌─────────────┐
      │ Change 3    │
      ├─────────────┤
      │ Change 2    │
      ├─────────────┤
      │ Change 1    │
      └─────────────┘
```

The last change is the first one to be undone.

This is LIFO:

Last In, First Out.

Relevant operations:

- `push()`
- `pop()`
- `top()`

## 44. Queues

Purpose: Process pending policy or payout requests.

For example:

```
Front
  |
  v
Request 1 -> Request 2 -> Request 3
                              |
                              v
                            Rear
```

This follows FIFO:

First In, First Out.

A request that enters first is processed first.

Relevant operations:

- `enqueue()`
- `dequeue()`
- `front()`

## 45. Maps

Purpose: Retrieve records using unique IDs.

Suppose we have 1,000 farmers.

Instead of manually checking every farmer to find F105, we can use:

```
map<string, Farmer> farmers;

farmers["F105"] = Farmer("Ali", 10);
```

Then:

```
cout << farmers["F105"].getName();
```

A `map` normally provides \\(O(\log n)\\) lookup, insertion and deletion.

An `unordered_map` generally provides average \\(O(1)\\) lookup, although worst-case performance can be \\(O(n)\\).

We can use maps for:

- Farmer ID lookup.
- Policy ID lookup.
- Transaction ID checks.
- District-based grouping.

## 46. Searching and sorting

Our application needs to retrieve and compare records.

Examples:

- Find a farmer by ID.
- Find all policies in Bahawalpur.
- Find the highest-risk district.
- Rank policies according to premium.
- Rank districts according to historical rainfall risk.

Possible algorithms:

| Algorithm      | Purpose                                 | Typical time complexity |
| -------------- | --------------------------------------- | ----------------------- |
| Linear search  | Find a record in an unsorted collection | \\(O(n)\\)              |
| Binary search  | Find a record in sorted data            | \\(O(\log n)\\)         |
| Bubble sort    | Demonstrate basic sorting               | \\(O(n^2)\\)            |
| Merge sort     | Efficiently sort larger datasets        | \\(O(n\log n)\\)        |
| Selection sort | Demonstrate selection-based sorting     | \\(O(n^2)\\)            |

We should select algorithms according to the collection and actual requirements.

## 47. Trees and recursion

These concepts need a little more thought because they are not essential to the core insurance calculations.

One possible application is a decision tree for classifying agricultural risk.

```
             Weather Risk
                  |
           Rainfall Analysis
             /         \
         Normal       Low Rainfall
                        |
                 Check Dry Spell
                   /       \
                Short     Long
                 |          |
              Moderate     High
```

This can demonstrate:

- Tree nodes.
- Parent-child relationships.
- Recursive traversal.
- Searching through decision branches.

However, we should only implement a tree if the course requires it or it adds meaningful functionality. A simple collection of `if-else` statements is sufficient for many trigger calculations.

## 48. Big O complexity

We should be prepared to explain the efficiency of our algorithms.

Examples:

| Operation                             | Expected complexity |
| ------------------------------------- | ------------------- |
| Read all \\(n\\) weather records      | \\(O(n)\\)          |
| Calculate seasonal rainfall           | \\(O(n)\\)          |
| Count heat days                       | \\(O(n)\\)          |
| Linear search for farmer              | \\(O(n)\\)          |
| Map lookup                            | \\(O(\log n)\\)     |
| Sort \\(n\\) records using merge sort | \\(O(n\log n)\\)    |
| Traverse a linked list                | \\(O(n)\\)          |

For memory complexity:

- A vector containing \\(n\\) weather records requires \\(O(n)\\) storage.
- A linked list containing \\(n\\) nodes requires \\(O(n)\\) storage.
- A recursive function may require \\(O(n)\\) stack space if it makes \\(n\\) nested calls.

We should calculate complexity for the algorithms we actually implement, not claim complexity without considering the code.

# PART 12. How we will organise the C++ project

## 49. Proposed folder structure

We should avoid putting the entire project into one `main.cpp` file.

A modular structure will make development easier.

```
KISAAN_AASRA/
│
├── main.cpp
│
├── farmer/
│   ├── Farmer.h
│   ├── Farmer.cpp
│   ├── Crop.h
│   └── RiskProfile.h
│
├── insurance/
│   ├── InsurancePolicy.h
│   ├── DroughtPolicy.h
│   ├── HeatPolicy.h
│   ├── PremiumCalculator.h
│   └── PricingStrategy.h
│
├── weather/
│   ├── WeatherRecord.h
│   ├── WeatherDataset.h
│   ├── WeatherAnalyzer.h
│   └── TriggerEngine.h
│
├── analytics/
│   ├── Payout.h
│   ├── Transaction.h
│   ├── PerformanceReport.h
│   └── BasisRiskAnalyzer.h
│
├── storage/
│   ├── FileHandler.h
│   └── FileHandler.cpp
│
├── data/
│   ├── weather.csv
│   ├── crop_yields.csv
│   ├── crop_calendar.csv
│   ├── farmers.csv
│   └── policies.csv
│
└── reports/
```

This is a proposed structure. We can adjust it once the shared interfaces and exact class responsibilities are settled.

## 50. How will data move through the system?

We will use CSV files as our initial storage format.

For example:

1. The application reads historical weather data from `weather.csv`.
2. The WeatherDataset class loads and stores the records.
3. The WeatherAnalyzer calculates weather indicators.
4. The TriggerEngine evaluates policy conditions.
5. The InsurancePolicy classes calculate applicable payouts.
6. The analytics module records transactions and produces reports.

We can use C++ file handling:

```
#include <fstream>
#include <sstream>
```

For CSV processing, we need to handle:

- Commas.
- Missing values.
- Dates.
- Invalid numerical values.
- Headers.
- District names.
- Duplicate records.

We should also preserve the original source files separately so that our processed data can be traced back to its source.

# PART 13. Important reports and application outputs

## 51. What will the application produce?

These are the main reports we want to generate.

1\. Historical Climate Report

Seasonal rainfall, temperature, dry spells and heat exposure.

2\. Agricultural Risk Report

Historical weather-related risk by district and crop season.

3\. Farmer Insurance Quote

Farmer details, selected coverage, sum insured and estimated premium.

4\. Weather Trigger Report

Whether drought or excessive-heat conditions were activated in a selected historical season.

5\. Payout Statement

Trigger details, payout calculation, amount and transaction record.

6\. Insurer Performance Report

Total premiums, total payouts, loss ratio and other financial indicators.

7\. Basis-Risk Report

Comparison between weather triggers and available district-level yield evidence.

8\. Policy Comparison Simulator

Compare alternative thresholds, coverage limits and loading assumptions.

## 52. What is the Policy Performance Simulator?

This is an especially useful feature.

Imagine an insurer wants to compare two drought policies.

Policy A

- Strike rainfall: 100 mm.
- Exit rainfall: 40 mm.
- Sum insured: PKR 100,000.

Policy B

- Strike rainfall: 90 mm.
- Exit rainfall: 30 mm.
- Sum insured: PKR 100,000.

The simulator applies both policies to the same historical seasons.

It then compares:

- Number of trigger activations.
- Average payout.
- Total historical payout.
- Pure premium rate.
- Gross premium under selected loading assumptions.
- Historical loss ratio.

This helps demonstrate that policy design involves trade-offs.

For example, a more sensitive policy may activate more frequently and provide greater protection, but it may also result in higher historical payouts and premiums.

The simulator does not prove which policy is best for every farmer. It provides evidence for comparing policy designs.

# PART 14. What makes our project technically credible?

## 53. The difference between a basic project and a strong project

Consider two versions of Kisaan Aasra.

| Basic implementation                 | Strong implementation                                                       |
| ------------------------------------ | --------------------------------------------------------------------------- |
| Uses manually entered weather values | Loads documented historical datasets                                        |
| Uses arbitrary thresholds            | Derives thresholds using historical distributions and agricultural evidence |
| Calculates one payout                | Replays policies across historical seasons                                  |
| Charges a fixed premium              | Uses historical loss-cost pricing                                           |
| Shows a simple farmer profile        | Analyses district and crop-season risk                                      |
| Calculates total payouts             | Evaluates loss ratios and policy performance                                |
| Claims to protect farmers            | Acknowledges and measures basis risk                                        |

We should aim for the second version.

It will require more work, but it will give us a much stronger academic project.

## 54. Important limitations we must understand

There are several things our system cannot reliably claim.

1\. Weather data is not field-level data.

ERA5-Land provides gridded reanalysis estimates. A grid observation is not necessarily the exact weather experienced on a particular farm.

2\. District-level yield is not individual farmer data.

A district's average yield cannot tell us exactly how much a particular farmer lost.

3\. Weather is not the only determinant of crop yield.

Irrigation, fertiliser, seed quality, pests and farming practices all influence production.

4\. Historical performance does not guarantee future performance.

Climate patterns can change. A policy that performed well historically may perform differently in future seasons.

5\. A good loss ratio does not automatically mean a good insurance product.

A product could be financially attractive to the insurer while offering inadequate protection to farmers.

6\. We are not building a commercially licensed insurance product.

This is an academic prototype. We are modelling the financial and technical mechanisms of parametric insurance, not offering actual coverage.

Being transparent about these limitations will make our work more credible, not less.

# PART 15. Our actual execution plan

Now that you understand the concept, let's translate it into work.

## 55. The order in which we should develop it

1. First: Establish the research foundation
   - Confirm available historical weather data.
   - Confirm historical wheat yield data.
   - Identify the crop calendar.
   - Decide the historical period we can realistically analyse.
   - Document the source and quality of each dataset.
   Our first milestone
2. Second: Prepare the datasets
   - Download weather records.
   - Select the relevant geographic grids.
   - Process rainfall and temperature.
   - Handle missing and duplicate observations.
   - Organise data into consistent CSV formats.
   - Validate rainfall against CHIRPS or PMD where possible.
3. Third: Build the insurance model
   - Define coverage periods.
   - Select the weather indicators.
   - Establish strike and exit thresholds.
   - Develop drought and heat payout formulas.
   - Calculate historical payouts.
   - Calculate pure and gross premiums.
   - Test the model on a separate historical period.
4. Fourth: Design the complete system
   - Finalise classes.
   - Draw the class diagram.
   - Define relationships.
   - Establish shared interfaces.
   - Allocate tasks to the four members.
   - Create the repository and folder structure.
5. Fifth: Start coding
   - Build and test each module independently.
   - Implement file handling.
   - Implement the required OOP concepts.
   - Implement meaningful DSA operations.
   - Maintain consistent naming and interfaces.
6. Sixth: Integrate and validate
   - Connect the four modules.
   - Run complete farmer-to-payout scenarios.
   - Test financial calculations independently.
   - Test invalid and missing data.
   - Check duplicate processing.
   - Compare results against the research model.
7. Seventh: Prepare the final submission
   - Complete the documentation.
   - Prepare the class diagram.
   - Explain OOP and DSA implementation.
   - Prepare test cases.
   - Prepare the demo.
   - Document limitations and future improvements.

## 56. What should we do before coding?

I would like us to prepare these foundational documents:

| Document                    | What it will contain                              |
| --------------------------- | ------------------------------------------------- |
| Project Scope               | Exactly what Kisaan Aasra will cover              |
| Research & Data Register    | Dataset sources, periods, formats and limitations |
| Insurance Model Document    | Thresholds, formulas, pricing and payout rules    |
| System Design Document      | Classes, attributes, methods and relationships    |
| Module Responsibility Sheet | Four members' responsibilities                    |
| Test Plan                   | Expected results and edge cases                   |

These documents will reduce confusion during development.

# PART 16. Questions you should be able to answer

Before we begin, I want you to be comfortable with these fundamental questions.

Project viva revision

2/12 reviewed

1\. What is Kisaan Aasra?

A C++-based parametric crop insurance simulation platform for wheat farmers in three South Punjab districts. It uses historical weather data to assess risk, estimate premiums, detect triggers and calculate payouts.

2\. What is parametric insurance?

Insurance in which a payout is calculated using a predefined measurable index, such as rainfall or temperature, rather than relying solely on individual crop damage assessment.

3\. Why did we choose wheat?

4\. Why only three districts?

5\. What are our two insurance triggers?

6\. What is basis risk?

7\. How will we calculate premiums?

8\. Why do we need historical yield data?

9\. Why are we using OOP?

10\. Why are we using DSA?

11\. Is Kisaan Aasra a real insurance company?

12\. What is the most important first step?

Reveal all answers

# PART 17. The bigger picture

There are three layers to this project.

## 1. Agricultural layer

Understanding the risk

Weather, rainfall, temperature, crop calendar, district yield and agricultural exposure.

## 2. Financial layer

Managing the risk

Insurance policies, premiums, coverage, triggers, payouts and loss ratios.

## 3. Technical layer

Building the system

C++, OOP, DSA, CSV processing, algorithms, integration and reporting.

All three layers must work together.

A technically impressive application with incorrect financial calculations is not a good project.

A sound financial model with fabricated weather data is not a good project either.

And good research that never becomes a working C++ application does not fulfil the programming objective.

We need all three.

## My final recommendation

Keep one central principle throughout the project:

Research first. Model second. Design third. Code fourth. Validate throughout.

I would also like us to maintain a clear distinction between three types of information:

- Verified data: Values obtained from documented, credible sources.
- Calculated results: Outputs generated from verified data using our formulas.
- Assumptions: Policy parameters and financial loadings that we have not independently established.

Never present the third category as the first.

That discipline will be one of the strongest aspects of Kisaan Aasra.

Our first actual working session should focus on the research foundation: finding out exactly what historical weather and wheat yield data we can obtain for all three districts. Once we establish that, we can build the rest of the project around what the evidence genuinely supports.

If you want, I can:

- Add example showing C++ code for payment calculation
- Explain how to integrate weather data into premium calculations
- Describe user interaction flow for insurance policy management