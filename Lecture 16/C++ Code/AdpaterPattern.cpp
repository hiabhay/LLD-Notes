// “Object adapter inherits target and has-a adaptee”
// they mean this: the adapter pretends to be what the client wants, but inside it secretly uses the old thing.

// “Inherits target” means the adapter looks like the interface the client expects. So the client can talk to the adapter as if it were the real thing. In your code, XmlDataProviderAdapter inherits IReports, so to the client it looks like a normal IReports object.

// “Has-a adaptee” means the adapter does not become the old class, it just keeps one inside it. In your code, XmlDataProviderAdapter has this line:
// XmlDataProvider* xmlProvider;
// So the adapter is not an XmlDataProvider, it just owns or points to one and uses it when needed.

// So in simple words: an object adapter is like a translator who wears the client’s uniform, but inside his pocket he carries a dictionary for the old language. The client talks to the translator in the new language, and the translator quietly uses the old system to get the job done.

// Now the second line:

// “Class adapter inherits both target and adaptee”
// means the adapter becomes both at the same time. It acts like what the client wants and also directly becomes the old class. This only works in languages that support multiple inheritance.

// So instead of having a pointer like XmlDataProvider* xmlProvider;, the adapter itself would inherit from XmlDataProvider. Then it can directly call getXmlData() because it is already an XmlDataProvider. It does not “have” one, it “is” one.

// In your example, you are using an object adapter.
// XmlDataProviderAdapter inherits IReports (so the client accepts it), and it has a XmlDataProvider inside it (so it can use the old XML logic). That perfectly matches the sentence: object adapter inherits target and has-a adaptee.

// You are not using a class adapter here, because your adapter does not inherit from XmlDataProvider. It only keeps a pointer to it. So your example is correct for explaining the “object adapter” case, not the “class adapter” case.

// You inherit what your code wants.
// You store and use what already exists.

#include <iostream>
#include <string>

using namespace std;

// 1. Target interface expected by the client
class IReports {
public:
    // now takes the raw data string and returns JSON
    virtual string getJsonData(const string& data) = 0;
    virtual ~IReports() {}
};

// 2. Adaptee: provides XML data from a raw input
class XmlDataProvider {
public:
    // Expect data in "name:id" format (e.g. "Alice:42")
    string getXmlData(const string& data) {
        size_t sep = data.find(':');
        string name = data.substr(0, sep);
        string id   = data.substr(sep + 1);
        // Build an XML representation
        return "<user>"
               "<name>" + name + "</name>"
               "<id>"   + id   + "</id>"
               "</user>";
    }
};

// 3. Adapter: implements IReports by converting XML → JSON
class XmlDataProviderAdapter : public IReports {
private:
    XmlDataProvider* xmlProvider;
public:
    XmlDataProviderAdapter(XmlDataProvider* provider) {
        this->xmlProvider = provider;
    }

    string getJsonData(const string& data) override {
        // 1. Get XML from the adaptee
        string xml = xmlProvider->getXmlData(data);

        // 2. Naïvely parse out <name> and <id> values
        size_t startName = xml.find("<name>") + 6;
        size_t endName   = xml.find("</name>");
        string name      = xml.substr(startName, endName - startName);

        size_t startId = xml.find("<id>") + 4;
        size_t endId   = xml.find("</id>");
        string id      = xml.substr(startId, endId - startId);

        // 3. Build and return JSON
        return "{\"name\":\"" + name + "\", \"id\":" + id + "}";
    }
};

// 4. Client code works only with IReports
class Client {
public:
    void getReport(IReports* report, string rawData) {
        cout << "Processed JSON: "
        << report->getJsonData(rawData)
        << endl;
    }
};

int main() {
    // 1. Create the adaptee
    XmlDataProvider* xmlProv = new XmlDataProvider();

    // 2. Make our adapter
    IReports* adapter = new XmlDataProviderAdapter(xmlProv);

    // 3. Give it some raw data
    string rawData = "Alice:42";

    // 4. Client prints the JSON
    Client* client = new Client();
    client->getReport(adapter, rawData);
    // → Processed JSON: {"name":"Alice", "id":42}

    // 5. Cleanup
    delete adapter;
    delete xmlProv;
    return 0;
}
