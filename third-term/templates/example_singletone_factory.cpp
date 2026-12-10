class Singleton {

private:

    static Singleton* ptr;

protected:

    Singleton(); 
    ~Singleton();

public:

    static Singleton* get_instance();

};

class Factory {

// доп баллы за использование с синглотоном 


};