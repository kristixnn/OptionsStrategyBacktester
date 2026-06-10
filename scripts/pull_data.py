import yfinance as yf
import pandas as pd
import os

OUTPUT = os.path.join(os.path.dirname(__file__), "../data/raw/aapl_ohlcv.csv")

ticker = yf.Ticker("AAPL")
df = ticker.history(period="5y", interval="1d")

df.index = df.index.strftime("%Y-%m-%d")
df.index.name = "date"
df = df[["Open", "High", "Low", "Close", "Volume"]]
df.columns = ["open", "high", "low", "close", "volume"]

os.makedirs(os.path.dirname(OUTPUT), exist_ok=True)
df.to_csv(OUTPUT)
print(f"Saved {len(df)} bars to {OUTPUT}")