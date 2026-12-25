#include <iostream>
#include <vector>
#include <memory>
#include <string>
using namespace std;

// Component
class FileSystem {
public:
    virtual void display(int level) const = 0;
    virtual int getSize() const = 0;

    virtual ~FileSystem() = default;
};

// Leaf
class File : public FileSystem {
private:
    string name;
    int size;

public:
    File(string name, int size)
        : name(name), size(size) {}

    void display(int level) const override {
        cout << string(level * 2, ' ')
             << "- " << name << endl;
    }

    int getSize() const override {
        return size;
    }
};

// Composite
class Folder : public FileSystem {
private:
    string name;
    vector<unique_ptr<FileSystem>> children;

public:
    Folder(string name) : name(name) {}

    void add(unique_ptr<FileSystem> item) {
        children.push_back(move(item));
    }

    void display(int level) const override {
        cout << string(level * 2, ' ')
             << "+ " << name << endl;

        for (const auto& child : children) {
            child->display(level + 1);
        }
    }

    int getSize() const override {
        int total = 0;

        for (const auto& child : children) {
            total += child->getSize();
        }

        return total;
    }
};

// Client
int main() {

    auto root = make_unique<Folder>("Root");

    auto documents = make_unique<Folder>("Documents");

    documents->add(
        make_unique<File>("Resume.pdf", 100)
    );

    documents->add(
        make_unique<File>("Notes.txt", 50)
    );

    auto photos = make_unique<Folder>("Photos");

    photos->add(
        make_unique<File>("Photo1.jpg", 200)
    );

    root->add(move(documents));
    root->add(move(photos));

    root->add(
        make_unique<File>("Video.mp4", 500)
    );

    cout << "File System Structure:\n";

    root->display(0);

    cout << "\nTotal Size: "
         << root->getSize() << " KB" << endl;

    return 0;
}
