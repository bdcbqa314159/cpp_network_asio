#include <boost/asio.hpp>
// #include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include <exception>
#include <functional>
#include <iostream>

boost::mutex global_stream_lock;

void workerThread(boost::shared_ptr<boost::asio::io_service>, int);

void timeHandler(const boost::system::error_code &);

int main() {

  boost::shared_ptr<boost::asio::io_service> io_svc(
      new boost::asio::io_service);

  boost::shared_ptr<boost::asio::io_service::work> worker(
      new boost::asio::io_service::work(*io_svc));

  global_stream_lock.lock();
  std::cout << "Wait for ten seconds to see what happen, ";
  std::cout << "otherwise press ENTER to exit!\n";
  global_stream_lock.unlock();

  boost::thread_group threads;

  for (int i = 1; i <= 5; ++i) {
    threads.create_thread(std::bind(&workerThread, io_svc, i));
  }

  boost::asio::deadline_timer timer(*io_svc);
  timer.expires_from_now(boost::posix_time::seconds(10));
  timer.async_wait(timeHandler);

  std::cin.get();
  io_svc->stop();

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

void timeHandler(const boost::system::error_code &ec) {

  if (ec) {
    global_stream_lock.lock();
    std::cout << "Error Message: " << ec << ".\n";
    global_stream_lock.unlock();
  } else {
    global_stream_lock.lock();
    std::cout << "You see this line because you have waited for 10 seconds.\n";
    std::cout << "Now press ENTER to exit.\n";
    global_stream_lock.unlock();
  }
}