#include <iostream>
#include <ostream>
#include "vec3.h"
#include "color.h"
#include "ray.h"

//set the color that the ray is pointing at black
color ray_color(const ray& r){
  vec3 unit_direction = unit_vector(r.direction());
  auto a = 0.5 * (unit_direction.y() + 1.0);
  return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
  // return color(0, 0, 0);black color
}

int main(){
  //image
  auto aspect_ration = 16.0 / 9.0;
  int image_width = 400;

  int image_height = int(image_width / aspect_ration);//400 / (16/9)
  image_height = (image_height < 1) ? 1 : image_height;

  //camera
  auto focal_length = 1.0;
  auto viewport_height = 2.0;
  auto viewport_width = viewport_height * (double(image_width) / image_height);// 3.55
  auto camera_center = point3(0, 0, 0);

  //calculate edges of theh viewport Vu and Vv
  auto viewport_u = vec3(viewport_width, 0, 0);
  auto viewport_v = vec3(0, -viewport_height, 0);

  // Calculate the horizontal and vertical delta vectors from pixel to pixel.
  auto delta_vu = viewport_u / image_width;//0.00889
  auto delta_vv = viewport_v / image_height; 

  // Calculate the location of the upper left pixel.
  auto viewport_upper_left = camera_center -
                            vec3(0, 0, focal_length) - 
                            viewport_u/2 - viewport_v/2;
  auto pixel00_loc = viewport_upper_left + 0.5 * (delta_vu + delta_vv);//center of top left pixel


  //render
  std::cout<< "P3\n" <<" "<< image_width << " " << image_height << "\n255\n";

  for(int j = 0; j < image_height; j++){
    std::clog << "\rScanLines remaining: " << (image_height - j) << " "<< std::flush;
    for(int i = 0; i < image_width; i++){
      auto pixel_center = pixel00_loc + (i* delta_vu) + (j * delta_vv);
      auto ray_direction = pixel_center - camera_center;
      ray r (camera_center, ray_direction);
      color pixel_color = ray_color(r);
      write_color(std::cout, pixel_color);
    }
    }
  std::clog << "\rDone.                                      \n";
}
