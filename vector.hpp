#ifndef VECTOR_HPP
#define VECTOR_HPP
#include <iostream>
#include <cstddef> // for size_t

using std::size_t;
using std::cout;
using std::endl;
using std::initializer_list;
using std::move;
using std::swap;
using std::out_of_range;


//funkcijos, kurias reikia igyvendinti:
/*
push_back() x

pop_back() x

insert() x 

erase() x

clear() x

resize() x

at() x 

operator[] x 

front()  x

back() x

size() x

capacity() x

empty() x

max_size() x

shrink_to_fit() x

reserve() x

begin() x

end() x
*/

template <typename A>
class Vector {
    private:
        A* data_; // Rodykle i bet kokio tipo A konteineri
        size_t size_; // Talpa, kiek elementų yra saugoma
        size_t capacity_; // Talpa, kiek elementų gali būti saugoma be perskirstymo

        void resize(size_t new_capacity) {
            double* new_data = new double[new_capacity];
            for (size_t i = 0; i < size_; ++i) {
                new_data[i] = data_[i];
            }
            delete[] data_;
            data_ = new_data;
            capacity_ = new_capacity;
        }

    public:
        Vector() : data_(nullptr), size_(0), capacity_(0) {} // Default konstruktorius

        Vector(size_t initial_capacity) : size_(0), capacity_(initial_capacity) { // Konstruktorius su pradiniu dydziu
            if (capacity_ > 0) {
                data_ = new double[capacity_];
            } else {
                data_ = nullptr;
            }
        }

        //konstruktorius su aibe
        Vector(std::initializer_list<double> init) : size_(init.size()), capacity_(init.size()) {
            data_ = new double[capacity_];
            size_t i = 0;
            for (const auto& value : init) {
                data_[i++] = value;
            }
        }

        Vector(const Vector& other) : size_(other.size_), capacity_(other.capacity_) { // Copy konstruktorius
            data_ = new double[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }

        Vector(Vector&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) { // Move konstruktorius
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }

        ~Vector() { // Destruktorius
            delete[] data_;
        }

        //=================operatoriai========================
        Vector& operator=(const Vector& other) { // Copy priskyrimo operatorius
            if (this != &other) {
                delete[] data_;
                size_ = other.size_;
                capacity_ = other.capacity_;
                data_ = new double[capacity_];
                for (size_t i = 0; i < size_; ++i) {
                    data_[i] = other.data_[i];
                }
            }
            return *this;
        }

        Vector& operator=(Vector&& other) noexcept { // Move priskyrimo operatorius
            if (this != &other) {
                delete[] data_;
                data_ = other.data_;
                size_ = other.size_;
                capacity_ = other.capacity_;
                other.data_ = nullptr;
                other.size_ = 0;
                other.capacity_ = 0;
            }
            return *this;
        }

        double& operator[](size_t index) {
            return data_[index];
        }

        const double& operator[](size_t index) const {
            return data_[index];
        }
        
        //=================metodai========================

        void push_back(double value) {
            data_[size_] = value;
            ++size_;
        }

        void pop_back() {
            if (size_ > 0) {
                data_[size_ - 1] = ~A; // Isvalome paskutinį elementą
                --size_;
            }
        }

        void insert(size_t index, double value) {
            for (size_t i = size_; i > index; --i) {
                data_[i] = data_[i - 1]; // Perkeliame elementus vienu indeksu i desine (is galo)
            }
            data_[index] = value;
            ++size_;
        }

        void erase(size_t index) { //vieno elemento istrynimas is pasirinktos vietos
            for (size_t i = index; i < size_ - 1; ++i) {
                data_[i] = data_[i + 1]; // Perkeliame elementus vienu indeksu i kaire
            }
            --size_;
        }

        void erase(size_t start, size_t end) { // keliu elementu istrynimas nuo start iki end
            if (start >= size_ || end >= size_ || start > end) {
                throw out_of_range("Invalid range for erase");
            }
            size_t count = end - start + 1;
            for (size_t i = start; i < size_ - count; ++i) {
                data_[i] = data_[i + count]; // Perkeliame elementus vienu indeksu i kaire
            }
            size_ -= count;
        }

        void clear() {
            size_ = 0; // duomenu neisvalome (nenunulinam ar panasiai), tik nurodome, kad dydis yra 0.
        }

        void resize(size_t new_size) {
            for(int i = size_; i < new_size; ++i) {
                data_[i] = A(); // Konstruojame naujus tuscius objektus
            }
            size_ = new_size;
        }

        double& at(size_t index) {
            if (index >= size_) {
                throw out_of_range("Index out of range");
            }
            return data_[index];
        }

        void front(){
            return data_[0];
        }

        void back() {
            return data_[size_-1]; // indeksavimas vyksta nuo 0 dazniausiai
        }

        bool empty() const {
            return size_==0 ? true : false;
        }

        void max_size() const {
            return std::numeric_limits<size_t>::max(); // Maksimalus dydis, kurį gali turėti vektorius
        }

        void shrink_to_fit() {
            if (size_<capacity_){
                capacity_ = size_; // Sumažiname talpą iki esamo dydžio
            }
        }

        void reserve(size_t new_capacity) {
            if (new_capacity > capacity_) {
                resize(new_capacity); // Padidiname talpą, jei reikia
            }
        }

        void begin() {
            return data_; // Grąžina rodyklę į pirmą elementą
        }

        void end() {
            return data_ + size_; // Grąžina rodyklę į vieną po paskutinio elemento
        }

        size_t size() const {
            return size_;
        }        
        
        void capacity() const {
            return capacity_;
        }
};

#endif // VECTOR_HPP