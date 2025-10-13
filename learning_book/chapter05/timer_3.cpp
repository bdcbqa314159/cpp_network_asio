#include <boost/asio.hpp>
// #include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include <exception>
#include <functional>
#include <iostream>

boost::mutex global_stream_lock;

void workerThread(boost::shared_ptr<boost::asio::io_service>, int);

void timeHandler(const boost::system::error_code &,
                 boost::shared_ptr<boost::asio::deadline_timer>,
                 boost::shared_ptr<boost::asio::io_service::strand>);

void print(int);

int main() {

  boost::shared_ptr<boost::asio::io_service> io_svc(
      new boost::asio::io_service);

  boost::shared_ptr<boost::asio::io_service::work> worker(
      new boost::asio::io_service::work(*io_svc));

  boost::shared_ptr<boost::asio::io_service::strand> strand(
      new boost::asio::io_service::strand(*io_svc));

  global_stream_lock.lock();
  std::cout << "otherwise press ENTER to exit!\n";
  global_stream_lock.unlock();

  boost::thread_group threads;

  for (int i = 1; i <= 5; ++i) {
    threads.create_thread(std::bind(&workerThread, io_svc, i));
  }

  strand->post(std::bind(&print, 1));
  strand->post(std::bind(&print, 2));
  strand->post(std::bind(&print, 3));
  strand->post(std::bind(&print, 4));
  strand->post(std::bind(&print, 5));

  boost::shared_ptr<boost::asio::deadline_timer> timer(
      new boost::asio::deadline_timer(*io_svc));

  timer->expires_from_now(boost::posix_time::seconds(1));
  timer->async_wait(strand->wrap(
      std::bind(&timeHandler, std::placeholders::_1, timer, strand)));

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

void timeHandler(const boost::system::error_code &ec,
                 boost::shared_ptr<boost::asio::deadline_timer> tmr,
                 boost::shared_ptr<boost::asio::io_service::strand> strand) {

  if (ec) {
    global_stream_lock.lock();
    std::cout << "Error Message: " << ec << ".\n";
    global_stream_lock.unlock();
  } else {
    global_stream_lock.lock();
    std::cout << "You see this every three seconds.\n";
    global_stream_lock.unlock();

    tmr->expires_from_now(boost::posix_time::seconds(1));
    tmr->async_wait(strand->wrap(
        std::bind(&timeHandler, std::placeholders::_1, tmr, strand)));
  }
}

void print(int number) {
  std::cout << "Number: " << number << "\n";
  boost::this_thread::sleep(boost::posix_time::milliseconds(500));
}