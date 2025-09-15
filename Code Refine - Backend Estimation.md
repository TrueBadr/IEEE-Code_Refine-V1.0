**Assumptions**
- There are about **1 million registered users**.
- About **100 thousand users use the system daily**.
- Each active user makes around **20 actions per day** (search, open a movie, write a review, etc.).
- The system has about **50 thousand movies** stored.
- The average size of one request or response is around **1 kilobyte**.
- Most of the actions are reading data, and a small part is writing data (for example creating reviews).
**Traffic Estimation**
- Total requests per day = 100,000 users × 20 actions = **2 million requests per day**.
- Average requests per second = 2 million ÷ 86,400 seconds = about **23 requests per second**.
- Peak load can be about 5 times higher in the evening, which is about **115 requests per second**.
**Storage Estimation**
- If users create about **10 thousand reviews per day**, and each review is about 1 kilobyte, that is **10 megabytes per day**.
- In one year this is about **3.7 gigabytes of reviews**.
- Movie data for 50 thousand movies is about **100 megabytes**.
- In total, the system may need about **4 gigabytes in the first year** for text data (without images or videos).
**Bandwidth Estimation**
- 2 million requests per day × 1 kilobyte per request = about **2 gigabytes of traffic per day** (without trailers or images).
- If trailers are included, they should be stored in a content delivery network because they are much larger.
**Cache Estimation**
- If we keep the most popular 100 thousand movies in cache, and each movie record is about 2 kilobytes, then the cache needs about **200 megabytes** of memory.
