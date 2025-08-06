#include <fstream>
#include <iostream>
#include <cmath>

using namespace std;


int findMandelbrot(double cr, double ci, int max_iterations){
    int i = 0;
    double zr = 0.0, zi = 0.0;
    while (i < max_iterations && zr * zr * zi * zi < 4.0){
        double temp = zr * zr - zi * zi + cr;
        zi = 2.0 * zr * zi + ci;
        zr = temp;
        i++;
    }

    return i;
}

double mapToReal(int x, int imageWidth, double minR, double maxR){
    double range = maxR - minR;
    return x * (range / imageWidth) + minR;
}

double mapToImaginary(int y, int imageHeight, double minI, double maxI){
    double range = maxI - minI;
    return y * (range / imageHeight) + minI;
}

int main(){
    ifstream fin("input.txt");
    int imageWidth, imageHeight, maxN;
    double minR, maxR, minI, maxI;
    if(!fin){
        cout << "Could not open file!" << endl;
        cin.ignore();
        return 0;
    }
    fin >> imageWidth >> imageHeight >> maxN;
    fin >> minR >> maxR >> minI >> maxI;
    fin.close();


    ofstream fout("output_image.ppm");
    fout << "P3" << endl; // magic number for ppm file
    fout << imageWidth << " " << imageHeight << endl;
    fout << "256" << endl; //max RGB value for pixel


    for(int y=0; y<imageHeight; y++){//rows
        for(int x=0; x<imageWidth; x++){//pixel in row
            double cr = mapToReal(x, imageWidth, minR, maxR);
            double ci = mapToImaginary(y, imageHeight, minI, maxI);

            int n = findMandelbrot(cr, ci, maxN);

            int r = ((int)(n * 7) % 256); // <--- Change this for more interesting colors
            int g = ((int)(n * 13) % 256); // <--- Change this for more interesting colors
            int b = ((int)(n * cosf(n)) % 256); // <--- Change this for more interesting colors

            fout << r << " " << g << " " << b << " ";
        }
        fout << endl;
    }
    fout.close();
    cout << "Finished!" << endl;
    return 0;
}

//512 512 100 -1.5 0.7 -1.0 1.0
