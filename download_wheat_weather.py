import cdsapi
import os
import calendar

client = cdsapi.Client()

dataset = "reanalysis-era5-land"

output_folder = "ERA5_Wheat_Data"
os.makedirs(output_folder, exist_ok=True)

# Wheat seasons: 2015 to 2025
# Each season runs from November of the previous year to April.
months_to_download = []

for season_year in range(2015, 2026):
    months_to_download.extend([
        (season_year - 1, 11),
        (season_year - 1, 12),
        (season_year, 1),
        (season_year, 2),
        (season_year, 3),
        (season_year, 4)
    ])

for year, month in months_to_download:

    month_str = f"{month:02d}"
    days_in_month = calendar.monthrange(year, month)[1]

    target = os.path.join(
        output_folder,
        f"weather_{year}_{month_str}.grib"
    )

    # Skip files that have already downloaded
    if os.path.exists(target) and os.path.getsize(target) > 0:
        print(f"Already downloaded: {target}")
        continue

    request = {
        "variable": [
            "2m_temperature",
            "total_precipitation"
        ],
        "year": str(year),
        "month": month_str,
        "day": [
            f"{day:02d}"
            for day in range(1, days_in_month + 1)
        ],
        "time": [
            f"{hour:02d}:00"
            for hour in range(24)
        ],
        "data_format": "grib",
        "download_format": "unarchived",
        "area": [
            30.5,  # North
            70.5,  # West
            27.5,  # South
            73.0   # East
        ]
    }

    print(f"\nDownloading {year}-{month_str}...")

    try:
        client.retrieve(dataset, request, target)
        print(f"SUCCESS: {target}")

    except Exception as error:
        print(f"FAILED: {year}-{month_str}")
        print(error)

print("\nDownload process finished.")