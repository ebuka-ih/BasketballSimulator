import math

import sqlite3
import matplotlib.pyplot as plt
import pandas as pd
from matplotlib.ticker import MultipleLocator

conn = sqlite3.connect("C:/Users/william/OneDrive/Documents/BasketballSimulator/Desktop/bin/Debug/net10.0/shots.db")
data = pd.read_sql_query("""
SELECT distance, shooting, consistency,
       velocity, angle, height, hoop_height,
       slope, made FROM shots""", conn)
conn.close()

grouped = (
    data.groupby(["shooting", "consistency", "distance"])["made"]
    .mean()
    .mul(100)
    .reset_index()
)

for consistency, group in grouped.groupby("consistency"):
    group = group.sort_values("shooting")

    plt.plot(group["shooting"],  group["made"], marker="o", label=f"Consistency: {consistency}")
    plt.xlabel("Shooting")
    plt.ylabel("Field Goal Percentage (%)")
    plt.title("Shooting vs. FG% by Consistency")
    plt.xlim(0, 100)
    plt.ylim(0, 100)
    plt.legend(title="Consistency")
    plt.grid(True)
plt.show()

shooting_values = sorted(grouped["shooting"].unique())

cols = 3
rows = math.ceil(len(shooting_values) / cols)

fig, axes = plt.subplots(
    rows, cols,
    figsize=(20, 5 * rows),
    sharex=False,
    sharey=False
)

axes = axes.flatten()

for i, shooting in enumerate(shooting_values):
    ax = axes[i]

    subset = grouped[grouped["shooting"] == shooting]

    for consistency, group in subset.groupby("consistency"):
        group = group.sort_values("distance")

        ax.plot(
            group["distance"],
            group["made"],
            marker="o",
            label=f"Shooting {shooting} / Consistency {consistency}"
        )
        for x, y in zip(group["distance"], group["made"]):
            ax.annotate(
                f"({x}, {y:.1f})",
                (x, y),
                textcoords="offset points",
                xytext=(0, 8),
                ha="center",
                fontsize=8
            )
    ax.set_title(f"Shooting: {shooting}")
    ax.set_xlabel("Distance (ft)")
    ax.yaxis.set_major_locator(MultipleLocator(5))
    ax.set_ylabel("Shooting Percentage (%)")
    ax.grid(True, alpha=0.3)
    ax.legend()

for i in range(len(shooting_values), len(axes)):
    axes[i].set_visible(False)

fig.suptitle("Shooting Percentage by Distance, Shooting & Consistency", fontsize=16)
plt.tight_layout()
plt.show()