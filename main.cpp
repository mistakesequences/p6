#include <iostream>

using namespace std;

int max_int = 100;
int min_int = -100;

class DynamicArray{
private:
    int size;
    int* data;
public:
    DynamicArray(int a){
        size = a;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = 0;
        }
    }
    DynamicArray(const DynamicArray& other) {
        size = other.size;
        data = new int[size];
        for(int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    ~DynamicArray(){
        delete[] data;
    }
    void print_array(){
        for(int i = 0; i < size; i++){
            cout << data[i] << " ";
        }
        cout << endl;
    }
    void setter(int i, int value){
            if(value < min_int or value > max_int or i > size - 1){
              throw invalid_argument("Value out of range");
            } else{
                data[i] = value;
            }
    }
    void getter(int i){
        if(i > size){
            throw  out_of_range("Invalid index");
        } else{
            cout << data[i];
        }
    }
    
    void push(int value) {
        if(value < min_int || value > max_int) {
            throw invalid_argument("Value out of range");
        } else{
            int* new_data = new int[size + 1];
            for(int i = 0; i < size; i++) {
                new_data[i] = data[i];
            }
            new_data[size] = value;
            delete[] data;
            data = new_data;
            size++;
        }
    }

    void add(DynamicArray& b){
        for(int i = 0; i < min(size, b.size); i++){
            data[i] += b.data[i];
        }
    }

    void minus(DynamicArray& b){
        for(int i = 0; i < min(size, b.size); i++){
            data[i] -= b.data[i];
        }
    }
};

int main() {
    int size;
    cout << "Enter size of array: " << endl;
    cin >> size;
    DynamicArray a(size);
    cout << "Enter elements of array: " << endl;
    int value;
    for(int i = 0; i < size; i++){
        cin >> value;
        try{
            a.setter(i, value);
        }catch(const invalid_argument& e){
            cout << e.what() << endl; 
            i--;
        }
    }
    DynamicArray b(a);
    cout << "a:" << endl;
    a.print_array();
    a.add(b);
    cout << "a+b(b=a):" << endl;
    a.print_array();
    b.minus(a);
    cout << "b-2a:" << endl;
    b.print_array();
    while(true){
        cout << "choose value to pushback" << endl;
        cin >> value;
        try{
            a.push(value);
            break;
        }catch(const invalid_argument& e){
            cout << e.what() << endl;
        }
    }
    a.print_array();
    return 0;
}
