FROM ubuntu:24.04

# Set timezone non-interactively
ENV DEBIAN_FRONTEND=noninteractive
ENV TZ=UTC

# Configure colorized terminal
ENV TERM=xterm-256color
ENV COLORTERM=truecolor
ENV FORCE_COLOR=1
ENV CLICOLOR=1

# Update package list and install base system
RUN apt-get update && \
    apt-get install -y \
        tzdata \
        vim \
        curl \
        wget \
        unzip \
        git \
        software-properties-common \
        ca-certificates \
        gnupg \
        lsb-release \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install core development tools with latest versions
RUN apt-get update && \
    apt-get install -y \
        build-essential \
        cmake \
        ninja-build \
        pkg-config \
        make \
        autotools-dev \
        libtool \
        autoconf \
        m4 \
        ccache \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install modern compilers and tools
RUN apt-get update && \
    apt-get install -y \
        gcc-13 \
        g++-13 \
        clang-15 \
        clang-format-15 \
        clang-tidy-15 \
        clang-tools-15 \
        libc++-15-dev \
        libc++abi-15-dev \
    && \
    update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-13 100 && \
    update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-13 100 && \
    update-alternatives --install /usr/bin/clang clang /usr/bin/clang-15 100 && \
    update-alternatives --install /usr/bin/clang++ clang++ /usr/bin/clang++-15 100 && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install debugging and analysis tools
RUN apt-get update && \
    apt-get install -y \
        gdb \
        valgrind \
        cppcheck \
        strace \
        ltrace \
        linux-tools-generic \
        lldb-15 \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install system libraries for network development
RUN apt-get update && \
    apt-get install -y \
        libssl-dev \
        libcrypto++-dev \
        zlib1g-dev \
        libbz2-dev \
        liblzma-dev \
        libzstd-dev \
        libcurl4-openssl-dev \
        libpcap-dev \
        libevent-dev \
        libev-dev \
        libuv1-dev \
        libsystemd-dev \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install latest Boost libraries (Boost 1.74+ has excellent Asio support)
RUN apt-get update && \
    apt-get install -y \
        libboost-all-dev \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install additional C++ development libraries
RUN apt-get update && \
    apt-get install -y \
        nlohmann-json3-dev \
        libfmt-dev \
        libspdlog-dev \
        libgtest-dev \
        libgmock-dev \
        libprotobuf-dev \
        protobuf-compiler \
        libgrpc++-dev \
        protobuf-compiler-grpc \
        libbenchmark-dev \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install mathematical and scientific computing libraries
RUN apt-get update && \
    apt-get install -y \
        libeigen3-dev \
        libgsl-dev \
        libblas-dev \
        liblapack-dev \
        libopenblas-dev \
        libarmadillo-dev \
        libfftw3-dev \
        libfftw3-mpi-dev \
        libhdf5-dev \
        libnetcdf-dev \
        libsqlite3-dev \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install parallel computing and high-performance libraries
RUN apt-get update && \
    apt-get install -y \
        libomp-dev \
        libtbb-dev \
        libopenmpi-dev \
        openmpi-bin \
        openmpi-common \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Install GPU computing and visualization libraries
RUN apt-get update && \
    apt-get install -y \
        opencl-headers \
        ocl-icd-opencl-dev \
        libopencv-dev \
        libvtk9-dev \
        libpng-dev \
        libjpeg-dev \
        libtiff-dev \
        libavcodec-dev \
        libavformat-dev \
        libswscale-dev \
        libgtk-3-dev \
        libcanberra-gtk3-dev \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Note: For network programming with Boost.Asio, system packages are usually sufficient
# If you need a package manager later, you can install vcpkg or conan as needed

# Set up environment variables for modern C++ development
ENV CXX_STANDARD=20
ENV CMAKE_CXX_STANDARD=20

# Install system utilities and terminal enhancements
RUN apt-get update && \
    apt-get install -y \
        net-tools \
        htop \
        tree \
        bash-completion \
        zsh \
        less \
        nano \
        tmux \
        screen \
        ripgrep \
        fd-find \
        bat \
        neofetch \
        jq \
        python3 \
        python3-pip \
    telnet \
    netcat-openbsd \
    && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*


# Install exa (better ls) from GitHub releases since it might not be in repos
RUN wget -O /tmp/exa.zip https://github.com/ogham/exa/releases/download/v0.10.1/exa-linux-x86_64-v0.10.1.zip && \
    cd /tmp && \
    unzip exa.zip && \
    mv bin/exa /usr/local/bin/ && \
    mv man/exa.1 /usr/share/man/man1/ && \
    mv man/exa_colors.5 /usr/share/man/man5/ && \
    rm -rf /tmp/exa.zip /tmp/bin /tmp/man /tmp/completions

# Configure colorized shell and aliases with modern tools
RUN echo 'export PS1="\[\033[01;32m\]\u@\h\[\033[00m\]:\[\033[01;34m\]\w\[\033[00m\]\$ "' >> /root/.bashrc && \
    echo 'alias ls="exa --color=auto --icons"' >> /root/.bashrc && \
    echo 'alias ll="exa -alF --color=auto --icons"' >> /root/.bashrc && \
    echo 'alias la="exa -A --color=auto --icons"' >> /root/.bashrc && \
    echo 'alias l="exa -CF --color=auto --icons"' >> /root/.bashrc && \
    echo 'alias tree="exa --tree --color=auto --icons"' >> /root/.bashrc && \
    echo 'alias grep="grep --color=auto"' >> /root/.bashrc && \
    echo 'alias fgrep="fgrep --color=auto"' >> /root/.bashrc && \
    echo 'alias egrep="egrep --color=auto"' >> /root/.bashrc && \
    echo 'alias cat="batcat --paging=never"' >> /root/.bashrc && \
    echo 'alias find="fd"' >> /root/.bashrc && \
    echo 'alias rg="ripgrep"' >> /root/.bashrc && \
    echo 'export CLICOLOR=1' >> /root/.bashrc && \
    echo 'export LSCOLORS=ExFxBxDxCxegedabagacad' >> /root/.bashrc

# Configure vim for better C++ development
RUN echo 'syntax on' > /root/.vimrc && \
    echo 'set number' >> /root/.vimrc && \
    echo 'set relativenumber' >> /root/.vimrc && \
    echo 'set background=dark' >> /root/.vimrc && \
    echo 'set tabstop=4' >> /root/.vimrc && \
    echo 'set shiftwidth=4' >> /root/.vimrc && \
    echo 'set expandtab' >> /root/.vimrc && \
    echo 'set autoindent' >> /root/.vimrc && \
    echo 'set smartindent' >> /root/.vimrc && \
    echo 'set hlsearch' >> /root/.vimrc && \
    echo 'set incsearch' >> /root/.vimrc && \
    echo 'colorscheme default' >> /root/.vimrc

# Create useful directories and sample configuration
RUN mkdir -p /work/examples /work/build /work/include /work/src && \
    echo '# Modern C++ Network Development with Boost.Asio' > /work/README.md && \
    echo '' >> /work/README.md && \
    echo 'This container is set up for modern C++ network programming with:' >> /work/README.md && \
    echo '- Latest GCC 13 and Clang 15 compilers' >> /work/README.md && \
    echo '- Boost libraries with excellent Asio support' >> /work/README.md && \
    echo '- Modern development tools (vcpkg, conan)' >> /work/README.md && \
    echo '- Network libraries (OpenSSL, libcurl, libevent, etc.)' >> /work/README.md && \
    echo '- Enhanced terminal with modern CLI tools' >> /work/README.md

WORKDIR /work