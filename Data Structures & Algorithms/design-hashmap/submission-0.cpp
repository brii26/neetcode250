class MyHashMap {
public:
    // the key will be the index, the value will be the elements[key];
    vector<int> elements;

    MyHashMap() : elements(1000001,-1) {
        
    }
    
    void put(int key, int value) {
        elements[key] = value;
    }
    
    int get(int key) {
        return elements[key];
    }
    
    void remove(int key) {
        elements[key]  = -1;
    }
};

/**
 * Your MyHashMap object will be instantiated and called as such:
 * MyHashMap* obj = new MyHashMap();
 * obj->put(key,value);
 * int param_2 = obj->get(key);
 * obj->remove(key);
 */