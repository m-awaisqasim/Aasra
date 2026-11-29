#include <iostream>
#include <fstream>
#include <string>

namespace moduleB
{
using namespace std;

double roundValue(double value)
	{
	    return (int)(value * 100 + 0.5) / 100.0;
	}

class WeatherRecord
	{
		private:
		    string date;
		    string district;
		    int day;
		    int month;
		    int year;
		    double rainfall;
		    double minTemp;
		    double maxTemp;
		    double avgTemp;
		
		public:
		    WeatherRecord(): date(""), district(""), day(0), month(0), year(0), rainfall(0.0), minTemp(0.0), maxTemp(0.0), avgTemp(0.0) {}
		    WeatherRecord(string d, string loc, int dd, int mm, int yy, double rain, double minT, double maxT, double avgT) : date(d), district(loc), day(dd), month(mm), year(yy), rainfall(rain), minTemp(minT), maxTemp(maxT), avgTemp(avgT) {}
		
		    string getDistrict() const { return district; }
		    int getDay() const { return day; }
		    int getMonth() const { return month; }
		    int getYear() const { return year; }
		    double getRainfall() const { return rainfall; }
		    double getMinTemp() const { return minTemp; }
		    double getMaxTemp() const { return maxTemp; }
		    double getAvgTemp() const { return avgTemp; }
		
		    bool isInSeason(const string& targetDistrict, int targetYear) const
			    {
			        return district == targetDistrict && year == targetYear && (month == 2 || month == 3);
			    }
	};

class WeatherIndex
	{
		public:
		    string district;
		    int year;
		    double totalRain;
		    double averageTemp;
		    double maximumTemp;
		    double lowest30Rain;
		    int longestDrySpell;
		    int lowHeatWindow;
		    int extremeHeatWindow;
		    string droughtRisk;
		    string heatRisk;
		
		    WeatherIndex()
		        : district(""), year(0), totalRain(0.0), averageTemp(0.0),
		          maximumTemp(0.0), lowest30Rain(-1.0), longestDrySpell(0),
		          lowHeatWindow(0), extremeHeatWindow(0),
		          droughtRisk("No Trigger"), heatRisk("No Trigger") {}
	};

class TriggerEngine
	{
		public:
		    string evaluateDrought(double rain) const
			    {
			        if (rain < 5.0)
			            return "Extreme";
			        if (rain >= 5.0 && rain <= 8.0)
			            return "Low";
			        return "No Trigger";
			    }
		
		    string evaluateHeat(int lowDays, int extremeDays) const
			    {
			        if (extremeDays >= 3)
			            return "Extreme";
			        if (lowDays >= 3)
			            return "Low";
			        return "No Trigger";
			    }
	};

class WeatherDataset
{
private:
    WeatherRecord* records;
    int size;
    int capacity;

    int parseInt(const string& value) const
	    {
	        int result = 0;
	        for (int i = 0; i < (int)value.length(); i++)
		        {
		            if (value[i] >= '0' && value[i] <= '9')
		                result = result * 10 + (value[i] - '0');
		        }
	        return result;
	    }

    double parseDouble(const string& value) const
    {
        double result = 0.0;
        double place = 0.1;
        bool point = false;
        bool negative = false;

        for (int i = 0; i < (int)value.length(); i++)
        {
            if (value[i] == '-' && i == 0)
                negative = true;
            else if (value[i] == '.')
                point = true;
            else if (value[i] >= '0' && value[i] <= '9')
            {
                int digit = value[i] - '0';
                if (point)
                {
                    result += digit * place;
                    place /= 10.0;
                }
                else
                    result = result * 10.0 + digit;
            }
        }

        return negative ? -result : result;
    }

    bool readRow(ifstream& file, string fields[]) const
    {
        for (int i = 0; i < 5; i++)
            fields[i] = "";

        int column = 0;
        char ch;
        bool found = false;

        while (file.get(ch))
        {
            if (ch == ',')
                column++;
            else if (ch == '\n')
                return found;
            else if (ch != '\r')
            {
                fields[column] += ch;
                found = true;
            }
        }
        return found;
    }

    bool comesBefore(const WeatherRecord& a, const WeatherRecord& b) const
    {
        if (a.getDistrict() != b.getDistrict())
            return a.getDistrict() < b.getDistrict();
        if (a.getYear() != b.getYear())
            return a.getYear() < b.getYear();
        if (a.getMonth() != b.getMonth())
            return a.getMonth() < b.getMonth();
        return a.getDay() < b.getDay();
    }

    void quickSort(int low, int high)
    {
        int i = low;
        int j = high;
        WeatherRecord pivot = records[(low + high) / 2];

        while (i <= j)
        {
            while (comesBefore(records[i], pivot))
                i++;
            while (comesBefore(pivot, records[j]))
                j--;

            if (i <= j)
            {
                WeatherRecord temp = records[i];
                records[i] = records[j];
                records[j] = temp;
                i++;
                j--;
            }
        }

        if (low < j)
            quickSort(low, j);
        if (i < high)
            quickSort(i, high);
    }

public:
    WeatherDataset(int maxCapacity = 20000) : size(0), capacity(maxCapacity)
	    {
	        records = new WeatherRecord[capacity];
	    }

    ~WeatherDataset()
	    {
	        delete[] records;
	    }

    bool loadCSV(const string& fileName, const string& district)
	    {
	        ifstream file(fileName.c_str());
	        if (!file.is_open())
	            return false;
	
	        string fields[5];
	        readRow(file, fields);
	        int loaded = 0;
	
	        while (readRow(file, fields))
	        {
	            if (size >= capacity || fields[0].length() < 10)
	                continue;
	
	            int day = parseInt(fields[0].substr(0, 2));
	            int month = parseInt(fields[0].substr(3, 2));
	            int year = parseInt(fields[0].substr(6, 4));
	
	            records[size] = WeatherRecord(
	                fields[0], district, day, month, year,
	                parseDouble(fields[1]), parseDouble(fields[2]),
	                parseDouble(fields[3]), parseDouble(fields[4])
	            );
	            size++;
	            loaded++;
	        }
	
	        file.close();
	        cout << district << " data loaded: " << loaded << " days" << endl;
	        return true;
	    }

    void sortRecords()
	    {
	        if (size > 1)
	            quickSort(0, size - 1);
	    }

    int getSize() const { return size; }
    WeatherRecord getRecord(int index) const { return records[index]; }
};

class RiskDecisionTree
{
public:
    string classify(bool hasExtreme, bool hasLow) const
    {
        if (hasExtreme)
            return "High Risk";
        if (hasLow)
            return "Moderate Risk";
        return "Low Risk";
    }
};

class WeatherAnalyzer
{
private:
    WeatherDataset dataset;
    TriggerEngine triggers;

public:
    bool isLoaded() const { return loaded; }
    bool loaded = false;
    bool loadDistricts()
    {
        if (loaded) return true;
        cout << "Loading weather data..." << endl;
        if (!dataset.loadCSV("data/bahawalnagar.csv", "Bahawalnagar") ||
            !dataset.loadCSV("data/bahawalpur.csv", "Bahawalpur") ||
            !dataset.loadCSV("data/rahim_yar_khan.csv", "Rahim Yar Khan"))
	        {
	            return false;
	        }

        dataset.sortRecords();
        cout << "All weather data loaded. Total records: " << dataset.getSize() << endl;
        loaded = true;
        return true;
    }

    WeatherIndex analyze(const string& district, int year) const
    {
        WeatherIndex result;
        result.district = district;
        result.year = year;

        WeatherRecord season[60];
        int count = 0;

        for (int i = 0; i < dataset.getSize(); i++)
	        {
	            WeatherRecord r = dataset.getRecord(i);
	            if (r.isInSeason(district, year) && count < 60)
		            {
		                season[count] = r;
		                count++;
		            }
	        }

        if (count == 0)
            return result;

        double tempTotal = 0.0;
        int dryStreak = 0;

        for (int i = 0; i < count; i++)
	        {
	            result.totalRain += season[i].getRainfall();
	            tempTotal += season[i].getAvgTemp();
	
	            if (season[i].getMaxTemp() > result.maximumTemp)
	                result.maximumTemp = season[i].getMaxTemp();
	
	            if (season[i].getRainfall() < 1.0)
		            {
		                dryStreak++;
		                if (dryStreak > result.longestDrySpell)
		                    result.longestDrySpell = dryStreak;
		            }
	            else
		            {
		                dryStreak = 0;
		            }
	        }

        result.averageTemp = tempTotal / count;

        if (count >= 30)
        {
            result.lowest30Rain = 999999.0;
            for (int i = 0; i <= count - 30; i++)
            {
                double rainWindow = 0.0;
                for (int j = i; j < i + 30; j++)
                    rainWindow += season[j].getRainfall();

                if (rainWindow < result.lowest30Rain)
                    result.lowest30Rain = rainWindow;
            }
        }

        for (int i = 0; i <= count - 5; i++)
        {
            int lowDays = 0;
            int extremeDays = 0;

            for (int j = i; j < i + 5; j++)
            {
                double temp = season[j].getMaxTemp();
                if (temp >= 35.0 && temp <= 37.0)
                    lowDays++;
                else if (temp >= 38.0)
                    extremeDays++;
            }

            if (lowDays > result.lowHeatWindow)
                result.lowHeatWindow = lowDays;
            if (extremeDays > result.extremeHeatWindow)
                result.extremeHeatWindow = extremeDays;
        }

        result.droughtRisk = triggers.evaluateDrought(result.lowest30Rain);
        result.heatRisk = triggers.evaluateHeat(result.lowHeatWindow, result.extremeHeatWindow);
        return result;
    }
};

class RiskProfile
	{
		private:
		    RiskDecisionTree decisionTree;
		
		public:
		    void display(const WeatherIndex& result) const
			    {
			        bool hasExtreme = (result.droughtRisk == "Extreme" || result.heatRisk == "Extreme");
			        bool hasLow = (result.droughtRisk == "Low" || result.heatRisk == "Low");
			        string overall = decisionTree.classify(hasExtreme, hasLow);
			
			        cout << "\n========== WEATHER REPORT ==========" << endl;
			        cout << "District: " << result.district << endl;
			        cout << "Year: " << result.year << endl;
			        cout << "Season: February - March" << endl;
			        cout << "Wheat Stage: Growth" << endl;
			        cout << "Total Rainfall: " << roundValue(result.totalRain) << " mm" << endl;
			        cout << "Average Temperature: " << roundValue(result.averageTemp) << " C" << endl;
			        cout << "Maximum Temperature: " << roundValue(result.maximumTemp) << " C" << endl;
			        cout << "Longest Dry Spell: " << result.longestDrySpell << " days" << endl;
			        cout << "Lowest 30-Day Rainfall: " << roundValue(result.lowest30Rain) << " mm" << endl;
			        cout << "Maximum Low-Heat Days in 5 Days: " << result.lowHeatWindow << endl;
			        cout << "Maximum Extreme-Heat Days in 5 Days: " << result.extremeHeatWindow << endl;
			        cout << "Drought Risk: " << result.droughtRisk << endl;
			        cout << "Heat Risk: " << result.heatRisk << endl;
			        cout << "Overall Risk: " << overall << endl;
			        cout << "====================================\n" << endl;
			    }
	};


WeatherAnalyzer& sharedAnalyzer() { static WeatherAnalyzer instance; return instance; }

}