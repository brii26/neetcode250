class MyHashSet {

public:
    vector<int> elements;

    MyHashSet() : elements(1000001,0) {}
    
    void add(int key) {
        elements[key] = 1;
    }
    
    void remove(int key) {
        elements[key] = 0;
    }
    
    bool contains(int key) {
        return (elements[key] == 1);
    }
};

/**
 * Your MyHashSet object will be instantiated and called as such:
 * MyHashSet* obj = new MyHashSet();
 * obj->add(key);
 * obj->remove(key);
 * bool param_3 = obj->contains(key);
 */