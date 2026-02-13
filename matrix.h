#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <memory>

template <typename T>
class matrix{
private:
    int row,col;
    std::unique_ptr<std::unique_ptr<T[]>[]> data;
    //std::unique_ptr<int[]> p = std::make_unique<int[]>(5);

public:
    matrix():row(0),col(0),data(nullptr){}
    matrix(int r,int c):row(r),col(c){
        data=std::make_unique<std::unique_ptr<T[]>[]>(row);

        for(int i=0;i<row;i++){
            data[i]=std::make_unique<T[]>(col);
        }
    }
    matrix(const matrix& other):row(other.row),col(other.col),data(std::make_unique<std::unique_ptr<T[]>[]>(other.row)){
        for(int i=0;i<row;i++){
            data[i]=std::make_unique<T[]>(col);
            for(int j=0;j<col;j++){
                data[i][j]=other.data[i][j];
            }
        }
    }

    matrix& operator=(const matrix& other){
        if(this!=&other){
            row=other.row;
            col=other.col;
            data=std::make_unique<std::unique_ptr<T[]>[]>(row);
            for(int i=0;i<row;i++){
                data[i]=std::make_unique<T[]>(col);
                for(int j=0;j<col;j++){
                    data[i][j]=other.data[i][j];
                }
            }
        }
        return *this;
    }

    T& operator()(int r,int c){
        if(r<0 || c<0 || r>=row || c>=col) throw std::out_of_range("Index out of range.");
        return data[r][c];
    }

    const T& operator()(int r,int c) const{
        if(r<0 || c<0 || r>=row || c>=col) throw std::out_of_range("Index out of range.");
        return data[r][c];
    }

    int getRow() const{
        return row;
    }

    int getColumn() const{
        return col;
    }

    void init(){
        for(int i=0;i<row;i++){
            for(int j=0;j<col;j++){
                data[i][j]=(i*i+j)%10;
            }
        }
    }

    void print() const{
        for(int i=0;i<row;i++){
            for(int j=0;j<col;j++){
                std::cout<<data[i][j]<<" ";
            }
            std::cout<<"\n";
        }
    }


};



#endif //MATRIX_H