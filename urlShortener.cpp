#include<bits/stdc++.h>
using namespace std;

class URLShortener{
private:
    unordered_map<string, string> longToShort;
    unordered_map<string, string> shortToLong;
    int counter = 0;
public:
    
    string base62(int num){
        string chars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
        string result;
        while(num > 0){
            result += chars[num % 62];
            num /= 62;
        }
        reverse(result.begin(), result.end());
        return result.empty() ? "0" : result;
    }

    string encode(string longUrl){
        if(longToShort.count(longUrl)) return longToShort[longUrl];

        string shortId = base62(counter);
        counter++;

        longToShort[longUrl] = shortId;
        shortToLong[shortId] = longUrl;
        return shortId;
    }

    string decode(string shortId){
        if(shortToLong.count(shortId)) return shortToLong[shortId];
        else return "";
    }
};

int main() {
    URLShortener url;

    // 1. Encode a single URL
    string shortId1 = url.encode("https://datadog.hq");
    cout << "Encoded: https://datadog.hq -> " << shortId1 << endl;
    cout << "Decoded: " << url.decode(shortId1) << endl << endl;

    // 2. Encode the SAME URL again (should return same shortId)
    string shortId2 = url.encode("https://datadog.hq");
    cout << "Repeated encode (same URL): " << shortId2 << endl;
    cout << "Decoded: " << url.decode(shortId2) << endl << endl;

    // 3. Encode MULTIPLE different URLs
    vector<string> urls = {
        "https://google.com",
        "https://openai.com",
        "https://shopify.com",
        "https://github.com"
    };

    for (auto &u : urls) {
        string sid = url.encode(u);
        cout << "Encoded: " << u << " -> " << sid << endl;
        cout << "Decoded: " << sid << " -> " << url.decode(sid) << endl << endl;
    }

    // 4. Decode an INVALID shortId
    cout << "Decoding invalid ID 'zzz': " << url.decode("zzz") << endl << endl;

    // 5. Stress test: encode many URLs to see base62 increment
    for (int i = 0; i < 70; i++) {
        string testUrl = "https://example.com/page" + to_string(i);
        string sid = url.encode(testUrl);
        cout << "Encoded " << testUrl << " -> " << sid << endl;
    }

    return 0;
}
