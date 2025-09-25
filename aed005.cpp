#include <iostream>

int main(){
  long int n, dim_camada, x, y;
  std::cin >> n;
  dim_camada = 1;
  while (dim_camada*dim_camada < n){
    dim_camada+=2;
  }
  long int pai = dim_camada*dim_camada;
  
  long int diff = pai - n;

  if(diff < dim_camada){
    x = dim_camada/2 - diff;
    y = dim_camada/2;
    std::cout<< "(" << x << "," << y << ")" << std::endl;
    return 0;
  }
  if (diff < (dim_camada-1)*2){
    x = dim_camada/2 - (dim_camada - 1);
    y = dim_camada/2 - (diff - (dim_camada - 1));
    std::cout<< "(" << x << "," << y << ")" << std::endl;
    return 0;
  }
  if (diff < (dim_camada-1)*3){
    x = dim_camada/2 - (dim_camada - 1) + diff - (dim_camada-1)*2 ;
    y = dim_camada/2 - (dim_camada - 1);
    std::cout<< "(" << x << "," << y << ")" << std::endl;
    return 0;
  }
  if (diff < (dim_camada-1)*4){
    x = dim_camada/2;
    y = dim_camada/2 - (dim_camada - 1) + diff - (dim_camada-1)*3;
    std::cout<< "(" << x << "," << y << ")" << std::endl;
    return 0;
  }
}