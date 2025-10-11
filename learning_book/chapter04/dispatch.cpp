#include <boost/asio.hpp>
// #include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include <functional>
#include <iostream>

boost::mutex global_stream_lock;

void workerThread(boost::shared_ptr<boost::asio::io_service> iosvc);
void dispatch(int i);
void post(int i);
void running(boost::shared_ptr<boost::asio::io_service> iosvc);

int main() {
  boost::shared_ptr<boost::asio::io_service> io_svc(
      new boost::asio::io_service);

  boost::shared_ptr<boost::asio::io_service::work> worker(
      new boost::asio::io_service::work(*io_svc));

  global_stream_lock.lock();
  std::cout << "The program will exit once all work has finished\n";
  global_stream_lock.unlock();

  boost::thread_group threads;

  threads.create_thread(std::bind(&workerThread, io_svc));

  io_svc->post(std::bind(&running, io_svc));

  worker.reset();
  threads.join_all();

  return 0;
}

void workerThread(boost::shared_ptr<boost::asio::io_service> iosvc) {
  global_stream_lock.lock();
  std::cout << "Thread Start.\n";
  global_stream_lock.unlock();

  iosvc->run();

  global_stream_lock.lock();
  std::cout << "Thread End.\n";
  global_stream_lock.unlock();
}

void dispatch(int i) {
  global_stream_lock.lock();
  std::cout << "dispatch() Function for i = " << i << std::endl;
  global_stream_lock.unlock();
}

void post(int i) {
  global_stream_lock.lock();
  std::cout << "post() Function for i = " << i << std::endl;
  global_stream_lock.unlock();
}

void running(boost::shared_ptr<boost::asio::io_service> iosvc) {
  for (int x = 0; x < 5; ++x) {
    iosvc->dispatch(std::bind(&dispatch, x));
    iosvc->post(std::bind(&post, x));
    boost::this_thread::sleep(boost::posix_time::milliseconds(1000));
  }
}