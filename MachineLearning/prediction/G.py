import math

import matplotlib.pyplot as plt
import pandas as pd
from matplotlib.ticker import MultipleLocator

data = pd.read_csv("C:/Users/william/OneDrive/Documents/BasketballSimulator/BasketballEngine/logs/shot_data.csv")

shot = data.iloc[-1]

# Values
bar_min = shot["barMin"]
bar_max = shot["barMax"]

make_min = shot["min"]
make_max = shot["max"]

ideal = shot["ideal"]
actual = shot["actualRelease"]

# Create visualization
fig, ax = plt.subplots(figsize=(12, 3))

# Full release bar
ax.barh(
    0,
    bar_max - bar_min,
    left=bar_min,
    height=0.35,
    alpha=0.2,
    label="Release Bar"
)

# Successful release window
ax.barh(
    0,
    make_max - make_min,
    left=make_min,
    height=0.35,
    alpha=0.6,
    label="Successful Window"
)

# Ideal release
ax.axvline(
    ideal,
    linestyle="--",
    linewidth=2,
    label="Ideal Release"
)

# Actual release
ax.axvline(
    actual,
    linewidth=2,
    label="Actual Release"
)

# Labels
ax.set_title(
    f"Release Bar | Distance: {shot['distance']} ft | "
    f"Shooting: {shot['shooting']} | "
    f"Consistency: {shot['consistency']}"
)

ax.set_xlabel("Release Angle (Degrees)")
ax.set_yticks([])

ax.legend(loc="upper right")
ax.grid(axis="x", alpha=0.3)

margin = (bar_max - bar_min) * 0.1
ax.set_xlim(bar_min - margin, bar_max + margin)

plt.tight_layout()
plt.show()
