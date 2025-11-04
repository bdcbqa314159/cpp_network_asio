#include <_stdio.h>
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

struct ClientContext : public boost::enable_shared_from_this<ClientContext> {

  boost::asio::ip::tcp::socket socket;

  std::vector<boost::uint8_t> recv_buffer;
  size_t recv_buffer_index;
  std::list<std::vector<boost::uint8_t>> send_buffer;

  ClientContext(boost::asio::io_service &io_service)
      : socket(io_service), recv_buffer_index(0) {
    recv_buffer.resize(4096);
  }

  ~ClientContext() = default;

  void close() {
    boost::system::error_code ec;
    socket.shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);
    socket.close(ec);
  }

  void onSend(const boost::system::error_code &ec,
              std::list<std::vector<boost::uint8_t>>::iterator itr) {
    if (ec) {
      global_stream_lock.lock();
      std::cout << "OnSend Error: " << ec << ".\n";
      global_stream_lock.unlock();
      close();

    } else {
      global_stream_lock.lock();
      std::cout << "Sent " << (*itr).size() << " bytes.\n";
      global_stream_lock.unlock();
    }
    send_buffer.erase(itr);

    // Start the next pending send
    if (!send_buffer.empty()) {
      boost::asio::async_write(
          socket, boost::asio::buffer(send_buffer.front()),
          boost::bind(&ClientContext::onSend, shared_from_this(),
                      boost::asio::placeholders::error, send_buffer.begin()));
    }
  }

  void send(const void *buffer, size_t length) {
    bool can_send_now = false;

    std::vector<boost::uint8_t> output;
    std::copy((const boost::uint8_t *)buffer,
              (const boost::uint8_t *)buffer + length,
              std::back_inserter(output));
    can_send_now = send_buffer.empty();

    send_buffer.push_back(output);
    if (can_send_now) {
      // Start the next pending send
      boost::asio::async_write(
          socket, boost::asio::buffer(send_buffer.front()),
          boost::bind(&ClientContext::onSend, shared_from_this(),
                      boost::asio::placeholders::error, send_buffer.begin()));
    }
  }

  void recv() {
    socket.async_read_some(
        boost::asio::buffer(&recv_buffer[recv_buffer_index],
                            recv_buffer.size() - recv_buffer_index),
        boost::bind(&ClientContext::onRecv, shared_from_this(),
                    boost::asio::placeholders::error,
                    boost::asio::placeholders::bytes_transferred));
  }

  void onRecv(const boost::system::error_code &ec, size_t bytes_transferred) {
    if (ec) {
      global_stream_lock.lock();
      std::cout << "OnRecv Error: " << ec << ".\n";
      global_stream_lock.unlock();

      close();
    } else {
      // Increase how many bytes we have saved up
      recv_buffer_index += bytes_transferred;

      // Debug information
      global_stream_lock.lock();

      std::cout << "Received " << bytes_transferred << " bytes.\n";
      global_stream_lock.unlock();

      global_stream_lock.lock();
      for (size_t x = 0; x < recv_buffer_index; ++x) {
        std::cout << std::hex << std::setfill('0') << std::setw(2)
                  << static_cast<int>(recv_buffer[x]) << " ";
        if ((x + 1) % 16 == 0) {
          std::cout << std::endl;
        }
      }
      std::cout << std::dec << std::endl;

      global_stream_lock.unlock();

      recv_buffer_index = 0;
      recv();
    }
  }
};

void onAccept(const boost::system::error_code &ec,
              boost::shared_ptr<ClientContext> clnt) {
  if (ec) {
    global_stream_lock.lock();
    std::cout << "OnAccept Error: " << ec << ".\n";
    global_stream_lock.unlock();
  } else {
    global_stream_lock.lock();
    std::cout << "OnAccept Success.\n";
    global_stream_lock.unlock();
    clnt->send("hi there", 9);
    clnt->recv();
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

  threads.create_thread(boost::bind(&workerThread, boost::ref(*io_service), 1));

  boost::shared_ptr<boost::asio::ip::tcp::acceptor> acceptor(
      new boost::asio::ip::tcp::acceptor(*io_service));

  boost::shared_ptr<boost::asio::ip::tcp::socket> socket(
      new boost::asio::ip::tcp::socket(*io_service));

  boost::shared_ptr<ClientContext> client(new ClientContext(*io_service));

  try {
    boost::asio::ip::tcp::resolver resolver(*io_service);
    boost::asio::ip::tcp::resolver::query query(
        "127.0.0.1", boost::lexical_cast<std::string>(4444));
    boost::asio::ip::tcp::endpoint endpoint = *resolver.resolve(query);

    acceptor->open(endpoint.protocol());
    acceptor->set_option(boost::asio::ip::tcp::acceptor::reuse_address(false));
    acceptor->bind(endpoint);
    acceptor->listen(boost::asio::socket_base::max_connections);
    acceptor->async_accept(client->socket,
                           [client](const boost::system::error_code &ec) {
                             onAccept(ec, client);
                           });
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