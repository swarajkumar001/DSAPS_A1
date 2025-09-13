#include <opencv2/opencv.hpp>
#include <iostream>


using namespace cv;
using namespace std;


// Finding energy map of the image......

    Mat EnergyMapFinder(const Mat &image) {
    Mat grayImage, gradX, gradY, absGradX, absGradY, energyMap;

    // Convert input image to grayscale
    cvtColor(image, grayImage, COLOR_BGR2GRAY);

    // Calculate gradients in X and Y direction using Sobel operator
    Sobel(grayImage, gradX, CV_16S, 1, 0, 3);
    Sobel(grayImage, gradY, CV_16S, 0, 1, 3);

    // Convert gradients to absolute values
    convertScaleAbs(gradX, absGradX);
    convertScaleAbs(gradY, absGradY);

    // Combine both gradients to compute the final energy map
    addWeighted(absGradX, 0.5, absGradY, 0.5, 0, energyMap);

    // Return the computed energy map

//     for (int i = 0; i < 1; i++) {
//     for (int j = 0; j < 1; j++) {
//         cout << i<<j<<(int)energyMap.at<uchar>(i, j) << " ";  // Cast if single channel 8-bit
//     }
//     cout << endl;
// }


    return energyMap;
}

  //horizontal seam finder.......
  void horizontalseamfinder(const Mat &energy_map, int *seam1) {
    int rows = energy_map.rows;
    int cols = energy_map.cols;

    float **energy = new float*[rows];
    for (int i = 0; i < rows; ++i) {
        energy[i] = new float[cols];
    }

    // Initialize first column of energy array with energy_map values
    for (int i = 0; i < rows; ++i) {
        energy[i][0] = energy_map.at<uchar>(i, 0);
    }

    // Compute cumulative energy for horizontal seams
    for (int j = 1; j < cols; ++j) {
        for (int i = 0; i < rows; ++i) {
            float minimumEnergyLeft;

            if (i == 0) {  // top row
                minimumEnergyLeft = min(energy[i][j-1], energy[i+1][j-1]);
            } else if (i == rows - 1) {  // bottom row
                minimumEnergyLeft = min(energy[i][j-1], energy[i-1][j-1]);
            } else {
                minimumEnergyLeft = min(min(energy[i][j-1], energy[i-1][j-1]), energy[i+1][j-1]);
            }

            energy[i][j] = energy_map.at<uchar>(i, j) + minimumEnergyLeft;
        }
    }

    // Find the minimum energy pixel in the last column
    float minimumEnergy = energy[0][cols - 1];
    int minRow = 0;
    for (int i = 1; i < rows; ++i) {
        if (energy[i][cols - 1] < minimumEnergy) {
            minimumEnergy = energy[i][cols - 1];
            minRow = i;
        }
    }
    seam1[cols - 1] = minRow;

    ///finding the seam path.....
    for (int j = cols - 2; j >= 0; --j) {
        int row = seam1[j + 1];
        int minrow = seam1[j + 1];

        if (row > 0 && energy[row - 1][j] < energy[minrow][j]) {
            minrow = row - 1;
        }
        if (row < rows -1 && energy[row + 1][j] < energy[minrow][j]) {
            minrow = row + 1;
        }

        seam1[j] = minrow;
    }

    // deteleting the dynamically allocated array....that is containg..
    for (int i = 0; i < rows; ++i) {
        delete[] energy[i];
    }
    delete[] energy;
}


//Horizontal seam removing.........
void horizontalseamremoval(Mat &image, int *seam1) {
    int rows = image.rows;
    int cols = image.cols;

    for (int i = 0; i < cols; ++i) {
        for (int j = seam1[i]; j < rows - 1; ++j) {
            image.at<Vec3b>(j, i) = image.at<Vec3b>(j+1,i);
        }
    }
    image = image(Rect(0, 0, cols, rows-1));
}





void verticalseamfinder(const Mat &energy_map,int *seam){
      int rows=energy_map.rows;
      int cols=energy_map.cols;

      float **energy = new float*[rows];

      for (int i = 0; i < rows; ++i) {
      energy[i] = new float[cols];
     }

     // initialise the firt row with the commulatiove energy it self.....
     for(int j=0;j<cols;j++){

        energy[0][j]=energy_map.at<uchar>(0, j);
     }
 
     // finding the minimum energy array...with the help of commulative energymap....
     float minimumenergyabove;

     for(int i=1;i<rows;i++){
        for(int j=0;j<cols;j++){

           if (j == 0) {//handeling left corner.....
                minimumenergyabove = min(energy[i-1][j], energy[i-1][j+1]);
           } 

           else if (j == cols - 1) {
                minimumenergyabove = min(energy[i-1][j], energy[i-1][j-1]); // hendeling right corner.....
           } 

           else {
                minimumenergyabove = min(min(energy[i-1][j], energy[i-1][j-1]), energy[i-1][j+1]);  //in between...
           }

            energy[i][j] = energy_map.at<uchar>(i, j) + minimumenergyabove;




        }
     }

     // Determine the vertical seam with minimum energy cost.......

        float minimumenergy;
        int lowpt= 0;
            for (int i = 1; i < cols; ++i) 
            {
            minimumenergy = energy[rows - 1][0];
                if (energy[rows - 1][i] < minimumenergy) {
                    minimumenergy = energy[rows - 1][i];
                    lowpt = i;
                }
            }
            seam[rows - 1] = lowpt;

    //finding the seam path.....
    for(int i = rows - 2; i >= 0; --i) {
        int col = seam[i + 1];
        int mincol = seam[i + 1];

        if (col > 0 && energy[i][mincol - 1] < energy[i][mincol]) {
            mincol = col - 1;
        }
        if (col < cols - 1 && energy[i][col + 1] < energy[i][mincol]) {
            mincol = col + 1;
        }
        seam[i] = mincol;
    }





     for (int i = 0; i < rows; ++i) {
       delete[] energy[i];  // Delete each dynamically allocated 
      }

     delete[] energy;  // Delete the array of pointers



}


// vertical seam removing .....storeed in seam[i]....
void verticalseamremoval(Mat &image, int *seam) {
    int rows = image.rows;
    int cols = image.cols;

    for (int i = 0; i < rows; ++i) {
        for (int j = seam[i]; j < cols - 1; ++j) {
            image.at<Vec3b>(i, j) = image.at<Vec3b>(i, j + 1);
        }
    }
    image = image(Rect(0, 0, cols - 1, rows));
}





// showing the seam line......during reducing the dimensions..
void ShowSeamvertical(Mat &image, int *seam) 
{
    for (int i = 0; i < image.rows; ++i) 
    {
        //image.at<Vec3b>(i, seam[i]) = 255;
        image.at<Vec3b>(i, seam[i]) = Vec3b(0,0,255);    
    }
}
 

// showing horizontal seam ......
void ShowSeamHorizontal(Mat &image, int *seam1) 
{
    for (int col = 0; col < image.cols; ++col) 
    {
        int row = seam1[col];
        if (row >= 0 && row < image.rows)  // boundary check
            image.at<Vec3b>(row, col) = Vec3b(0, 255, 0);
    }
}





int main(int argc, char **argv){
   
    if (argc != 4) {
        cout << "it will excute in by giving : " << " <image_path> <width> <height>" << endl;
        return -1;
    }

    string image_path=argv[1];
    int height=atoi(argv[2]); // second argument shoulb be height... 
    int width=atoi(argv[3]);  // third argument should be width...

    Mat image=imread(image_path);
    
    // checking error....
    if(image.empty()){
        cout << "Error: Unable to open the image " << endl;
        return -1;  // Signals error to the operating system

    }

    if (height <= 0 || height >= image.rows) {
        cout << "Given height is invalid. image height is: " << image.rows << endl;
        return -1;
    }

    if (width <= 0 || height >= image.cols) {
        cout << "Given width is invalid.. image width is: " << image.cols << endl;
        return -1;
    }

    // if (strlen(image_path) == 0) {
    // cout << "Image path cannot be empty." << endl;
    // return -1;
    // }
    // handeling negative and zero dimensions ....
    if (height <= 0) {
        cout << "Error: height can not be 0 or in -ve dimension.." << endl;
        return -1;
    }

    if (width <= 0) {
        cout << "Error: Width can not be 0 or -ve dimension..." << endl;
        return -1;
    }
  

    //
    int *seam = new int[image.rows](); //initialize with zero ....

    // for( int i=0;i<12;i++){
    //     cout<<seam[i]<<" "<<endl;
    // }


    // reducing width of the image .......
    while (image.cols > width) {
        Mat energy_map = EnergyMapFinder(image);

        verticalseamfinder(energy_map, seam);
        ShowSeamvertical(image, seam);

        imshow("Reducing width of image...", image);
        waitKey(50);

        verticalseamremoval(image, seam);
    }

    imwrite("reduced_width_image.jpg", image);
    image = imread("reduced_width_image.jpg");


    delete []seam;

    int *seam1 = new int[image.cols]();

    // reducing height of the image .......
    while (image.rows > height) {
        Mat energy_map = EnergyMapFinder(image);

        horizontalseamfinder(energy_map, seam1);
        ShowSeamHorizontal(image, seam1);

        imshow("Reducing height of image...", image);
        waitKey(50);

        horizontalseamremoval(image, seam1);
    }

      delete []seam1;


    imwrite("final_image.jpg", image);
    imshow("Final image", image);
    waitKey(0);

     //delete []seam1;

    return 0;
}


//command to run.....in ubuntu
//g++ 2025202016_A1_Q1.cpp -o q1 `pkg-config --cflags --libs opencv4`
//./q1 sample1.jpeg 900 900
