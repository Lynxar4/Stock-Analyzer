A stock analyzer that can rank stocks against each other and run strategies on historical data.

Built in visual studio with C++ and requires C++ 20 minimum to run. Requires a FINNHUB_API_KEY environment variable to access financial data. Libraries used include nlohmann/json and httplib with OpenSSL. The libraries are listed in vcpkg.json and install automatically when you build if vcpkg is set up in Visual Studio.

## How to open
Open the Stock calculator.slnx file in Visual Studio and build.

## How to use
Stocks can be inputted manually or in a txt file in the project folder with stock symbols separated by spaces. Type the file name without .txt when prompted. For the backtester, a CSV file is expected in the backtest folder and isn't included in this repo. The format of the file should have date and closing price for the first 2 fields (format of Nasdaq's historical data). Similarly, type the file name without .csv when prompted.

## Limits and future additions
- A fourth option to estimate the price of a stock
- Backtester trades at the day's close with no fees
- Backtester only covers 2 simple strategies right now
