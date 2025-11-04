#include <boost/asio.hpp>
#include <boost/bind/bind.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include <boost/thread/mutex.hpp>
#include <iostream>
#include <string>

boost::mutex global_stream_lock;

void workerThread(boost::asio::io_service &io_service, int counter) {

  global_stream_lock.lock();
  std::cout << "Thread " << counter << " Start.\n";
  global_stream_lock.unlock();

  while (true) {
    try {
      boost::system::error_code ec;
      io_service.run(ec);
      if (ec) {
        global_stream_lock.lock();
        std::cout << "Message: " << ec << ".\n";
        global_stream_lock.unlock();
      }
      break;
    } catch (std::exception &ex) {
      global_stream_lock.lock();
      std::cout << "Exception: " << ex.what() << ".\n";
      global_stream_lock.unlock();
    }
  }
  global_stream_lock.lock();
  std::cout << "Thread " << counter << " End.\n";
  global_stream_lock.unlock();
}

void onAccept(const boost::system::error_code &ec) {
  if (ec) {
    global_stream_lock.lock();
    std::cout << "OnAccept Error: " << ec << ".\n";
    global_stream_lock.unlock();
  } else {
    global_stream_lock.lock();
    std::cout << "OnAccept Success.\n";
    global_stream_lock.unlock();
  }
}

int main() {

  boost::shared_ptr<boost::asio::io_service> io_service(
      new boost::asio::io_service);
  boost::shared_ptr<boost::asio::io_service::work> work(
      new boost::asio::io_service::work(*io_service));
  boost::shared_ptr<boost::asio::io_service::strand> strand(
      new boost::asio::io_service::strand(*io_service));

  global_stream_lock.lock();
  std::cout << "Press ENTER to exit!\n";
  global_stream_lock.unlock();

  boost::thread_group threads;

  for (size_t i = 1; i <= 2; ++i) {
    threads.create_thread(
        boost::bind(&workerThread, boost::ref(*io_service), i));
  }

  boost::shared_ptr<boost::asio::ip::tcp::acceptor> acceptor(
      new boost::asio::ip::tcp::acceptor(*io_service));

  boost::shared_ptr<boost::asio::ip::tcp::socket> socket(
      new boost::asio::ip::tcp::socket(*io_service));

  try {
    boost::asio::ip::tcp::resolver resolver(*io_service);
    boost::asio::ip::tcp::resolver::query query(
        "127.0.0.1", boost::lexical_cast<std::string>(4444));
    boost::asio::ip::tcp::endpoint endpoint = *resolver.resolve(query);

    acceptor->open(endpoint.protocol());
    acceptor->set_option(boost::asio::ip::tcp::acceptor::reuse_address(false));
    acceptor->bind(endpoint);
    acceptor->listen(boost::asio::socket_base::max_connections);
    acceptor->async_accept(
        *socket, boost::bind(&onAccept, boost::asio::placeholders::error));

    global_stream_lock.lock();
    std::cout << "Connecting to " << endpoint.address() << "...\n";
    global_stream_lock.unlock();

  } catch (std::exception &ex) {
    global_stream_lock.lock();
    std::cout << "Exception: " << ex.what() << ".\n";
    global_stream_lock.unlock();
  }

  std::cin.get();

  boost::system::error_code ec;
  acceptor->close(ec);
  socket->shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);
  socket->close(ec);

  io_service->stop();
  threads.join_all();

  return 0;
}