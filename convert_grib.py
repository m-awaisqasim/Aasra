
import xarray as xr
import pandas as pd

GRIB_FILE = "data.grib"

# GRIB short names and output column names
variables = {
    "2t": "temperature_k",
    "tp": "precipitation_accumulated_m",
    "swvl1": "soil_moisture",
    "pev": "potential_evaporation_m"
}

frames = []

def extract_variable(short_name, output_name):

    print(f"Reading {short_name}...")

    ds = xr.open_dataset(
        GRIB_FILE,
        engine="cfgrib",
        backend_kwargs={
            "filter_by_keys": {"shortName": short_name},
            "indexpath": ""
        }
    )

    # Get the weather variable
    da = ds[list(ds.data_vars)[0]]

    df = da.to_dataframe(
        name=output_name
    ).reset_index()

    # Get actual observation timestamps
    if "valid_time" in df.columns:
        df["timestamp"] = pd.to_datetime(df["valid_time"])

    elif "time" in df.columns and "step" in df.columns:
        df["timestamp"] = (
            pd.to_datetime(df["time"]) +
            pd.to_timedelta(df["step"])
        )

    else:
        df["timestamp"] = pd.to_datetime(df["time"])

    # Standardise coordinate names
    df = df.rename(columns={
        "lat": "latitude",
        "lon": "longitude"
    })

    required = [
        "timestamp",
        "latitude",
        "longitude",
        output_name
    ]

    df = df[required].drop_duplicates(
        subset=["timestamp", "latitude", "longitude"]
    )

    ds.close()

    return df


# Extract all four variables
for short_name, output_name in variables.items():

    try:
        df = extract_variable(short_name, output_name)
        frames.append(df)

        print(f"{output_name}: {len(df)} records")

    except Exception as e:
        print(f"Could not extract {short_name}: {e}")


# Merge all variables
if not frames:
    raise RuntimeError("No variables could be extracted.")

hourly = frames[0]

for df in frames[1:]:
    hourly = hourly.merge(
        df,
        on=["timestamp", "latitude", "longitude"],
        how="outer",
        validate="one_to_one"
    )

# Convert temperature Kelvin to Celsius
if "temperature_k" in hourly:
    hourly["temperature_c"] = (
        hourly["temperature_k"] - 273.15
    )

# Preserve raw accumulated precipitation.
# Do NOT sum these values as hourly rainfall.
hourly = hourly.sort_values(
    ["latitude", "longitude", "timestamp"]
)

# Export hourly data
hourly.to_csv(
    "output/hourly_weather.csv",
    index=False
)

print("\nHourly CSV created successfully!")
print(hourly.head())


# --------------------------------
# DAILY WEATHER PROCESSING
# --------------------------------

hourly["date"] = hourly["timestamp"].dt.floor("D")

# 1. Daily temperature statistics
daily_temperature = (
    hourly.groupby([
        "date", "latitude", "longitude"
    ])
    .agg(
        tmin_c=("temperature_c", "min"),
        tmax_c=("temperature_c", "max")
    )
    .reset_index()
)

# 2. Daily rainfall
# ERA5-Land 00 UTC accumulation belongs
# to the PREVIOUS calendar day.

rain = hourly[
    hourly["timestamp"].dt.hour == 0
].copy()

rain["date"] = (
    rain["timestamp"].dt.floor("D")
    - pd.Timedelta(days=1)
)

rain["rainfall_mm"] = (
    rain["precipitation_accumulated_m"] * 1000
)

daily_rainfall = rain[
    ["date", "latitude", "longitude", "rainfall_mm"]
]

# 3. Combine daily temperature and rainfall
daily = daily_temperature.merge(
    daily_rainfall,
    on=["date", "latitude", "longitude"],
    how="left"
)

# Export
daily.to_csv(
    "output/daily_weather.csv",
    index=False
)

print("\nDaily weather CSV created!")
print(daily.head())
