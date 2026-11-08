
import pandas as pd

# 1. Read the original hourly CSV
df = pd.read_csv("hourly_Bahawalpur.csv")

# 2. Convert timestamps into datetime format
df["valid_time"] = pd.to_datetime(
    df["valid_time"],
    format="ISO8601",
    utc=True
)

# 3. Convert UTC timestamps to Pakistan local time (UTC+5)
df["local_time"] = df["valid_time"] + pd.Timedelta(hours=5)

# 4. Convert temperature from Kelvin to Celsius
df["temperature_C"] = df["t2m"] - 273.15

# 5. Convert precipitation from metres to millimetres
df["rainfall_mm"] = df["tp"] * 1000

# 6. Convert solar radiation from J/m² to MJ/m²
df["solar_MJ_m2"] = df["fdir"] / 1_000_000

# 7. Extract the local calendar date
df["date"] = df["local_time"].dt.date

# 8. Group hourly records by date and calculate daily values
daily = df.groupby("date").agg(
    daily_rainfall_mm=("rainfall_mm", "sum"),
    average_temperature_C=("temperature_C", "mean"),
    minimum_temperature_C=("temperature_C", "min"),
    maximum_temperature_C=("temperature_C", "max"),
    daily_solar_radiation_MJ_m2=("solar_MJ_m2", "sum"),
    temperature_hours=("temperature_C", "count"),
    rainfall_hours=("rainfall_mm", "count"),
    solar_hours=("solar_MJ_m2", "count")
).reset_index()

# 9. Keep only complete days with all 24 hourly observations
daily = daily[
    (daily["temperature_hours"] == 24) &
    (daily["rainfall_hours"] == 24) &
    (daily["solar_hours"] == 24)
].copy()

# 10. Add year and month columns
daily["date"] = pd.to_datetime(daily["date"])
daily["year"] = daily["date"].dt.year
daily["month"] = daily["date"].dt.month

# 11. Remove temporary checking columns
daily = daily.drop(columns=[
    "temperature_hours",
    "rainfall_hours",
    "solar_hours"
])

# 12. Save the cleaned daily dataset
daily.to_csv("daily_Bahawalpur.csv", index=False)

print("Daily dataset created successfully!")
print("Total complete days:", len(daily))
print(daily.head())

