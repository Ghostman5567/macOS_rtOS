import pandas as pd

data = pd.read_csv("realtime.csv")
print(data.head())
print("Columns:", data.columns)

