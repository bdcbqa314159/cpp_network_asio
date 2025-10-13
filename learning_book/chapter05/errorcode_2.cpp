#include <boost/asio.hpp>
// #include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include <exception>
#include <functional>
#include <iostream>
#include <stdexcept>

boost::mutex global_stream_lock;

void workerThread(boost::shared_ptr<boost::asio::io_service>, int);

void throwAnException(boost::shared_ptr<boost::asio::io_service>);

int main() {

  boost::shared_ptr<boost::asio::io_service> io_svc(
      new boost::asio::io_service);

  boost::shared_ptr<boost::asio::io_service::work> worker(
      new boost::asio::io_service::work(*io_svc));

  global_stream_lock.lock();
  std::cout << "The program will exit once all work has finished\n";
  global_stream_lock.unlock();

  boost::thread_group threads;

  for (int i = 1; i <= 5; ++i) {
    threads.create_thread(std::bind(&workerThread, io_svc, i));
  }

  io_svc->post(std::bind(&throwAnException, io_svc));

  threads.join_all();

  return 0;
}

void workerThread(boost::shared_ptr<boost::asio::io_service> iosvc,
                  int counter) {
  global_stream_lock.lock();
  std::cout << "Thread " << counter << " Start.\n";
  global_stream_lock.unlock();
  while (true) {
    try {
      boost::system::error_code ec;
      iosvc->run(ec);

      if (ec) {
        global_stream_lock.lock();
        std::cout << "Error occurred: " << ec.message() << "\n";
        global_stream_lock.unlock();
      }
      break;

    } catch (std::exception &ex) {
      global_stream_lock.lock();
      std::cout << "Exception Message: " << ex.what() << ".\n";
      global_stream_lock.unlock();
    }
  }
  global_stream_lock.lock();
  std::cout << "Thread " << counter << " End.\n";
  global_stream_lock.unlock();
}

void throwAnException(boost::shared_ptr<boost::asio::io_service> iosvc) {
  global_stream_lock.lock();
  std::cout << "Throw Exception\n";
  global_stream_lock.unlock();

  iosvc->post(std::bind(&throwAnException, iosvc));

  throw(std::runtime_error("The Exception !!!"));
}