#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

int on_bridge=0;
int to_east_count =0; // maqet mimavali manqanebis raodenoba romlebic rigshi dganan
int to_west_count= 0;
int onedir_count=0;
int to_east = true;  // svla gvaqvs eastisken gashevbuli
pthread_mutex_t lock;
pthread_cond_t cond;
pthread_cont_t empty_bridge_cond;
pthread_cond_t to_east_cond;
pthread_cond_t to_west_cond;

bool change =false;

void* func (void* arg){
  bool west_to_east = (bool) arg;
  while(true){

   //tu xidze 3 kacia velodebi rom adgii gachndes
    pthread_mutex_lock(&lock);
    while(on_bridge==3){ 
      pthread_cond_wait(&cond, &lock);
    }
   // pthread_mutex_unlock(&lock);


   // pthread_mutex_lock(&lock);
    //tu xidze 5kaci gavushjvit erti mimartulebit da meorte mxirdan gvelodebian
    if(to_east && onedir_count==5 && to_west_count>0){
      //to_east=false;
      change=true;
      onedir_count=0;
       //pthread_broadcast(&to_west_cond);
    }else if(!to_east && onedir_count==5 && to_east_count>0){
      //to_east=true;
      change=true;
      onedir_count=0;
     // pthread_broadcast(&to_east_cond);
    }
  
    if(change){  // tu cvlileba mxoda davelodot sanam ar daacarieldeba xidi
      while(on_bridge!=0){
        pthread_cond_wait(&empty_bridge_cond);
      }

      if(on_bridge==0){
        if(to_east){
          to_east=false;
          pthread_broadcast(&to_west_cond, &lock); //vamcnot mag mxares wamsvllebs rom sheicvala mimartuleba
        }else{
          to_east=true;
          pthread_broadcast(&to_east_cond, &lock);
        }
        change=false;
      }
    }
    //pthread_mutex_unlock(&lock);

   // pthread_mutex_lock(&lock);
    if(west_to_east){
      to_east_count++; /rigshi dgebian 
      while(!to_east){
        pthread_cond_wait(&to_east_cond, &lock); //elodebian sanam ar sheicvleba mimartuleba
      }
    }else{
      to_west_count++;
      while(to_east){
        pthread_cond_wait(&to_west_cond, &lock);
      }
    }
  break;}

  
   // pthread_mutex_lock(&lock);
    if(west_to_east ){  
      to_east_count--;//agar vdgavar rigshi
    }else{
      to_west_count--;
    }
     onedir_count++; 
     on_bridge++;
    pthread_mutex_unlock(&lock);

    sleep(10) //gzashia


    pthread_mutex_lock(&lock);
    on_bridge--;  //gaiara
     pthread_cond_broadcast(&cond); //or signal  //tu adgili ar iyo da gachdna xidze
    if(on_bridge==0) pthread_cond_brodcast(&empty_bridge_cond);
    pthread_mutex_unlock(&lock);

 // }
}

void ProcessCar(bool west_to_east) {
  // IMPLEMENT

  pthread_t cart;
  pthread_create(&cart, 0, func, west_to_east);
}

int main(int argc, char** argv) {
  pthread_mutex_init(&lock, 0);
  pthread_cond_init(&cond, 0);
  pthread_cond_init(&empty_bridge_cond, 0);
  pthread_cond_init(&to_east_cond, 0);
  pthread_cond_init(&to_west_cond, 0);
  //here should go code of calling processCar
  pthread_mutex_destroy(&lock);
  pthread_cond_destroy(&cond);
  pthread_cond_destroy(&empty_bridge_cond);
  pthread_cond_destroy(&to_east_cond);
  pthread_cond_destroy(&to_west_cond);
  return 0;
}
