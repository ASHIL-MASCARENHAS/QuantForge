auto pricing_error = [&](double sigma)
    {
        MarketData adjusted = market;
        adjusted.volatility = sigma;

        return BlackScholesPricer{}
            .price(option, adjusted)
            .price
            - market_price;
    };