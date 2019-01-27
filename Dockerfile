FROM atlas/analysisbase:21.2.51

ADD . /dilep

WORKDIR /dilep/build

RUN source ~/release_setup.sh && \
    sudo chown -R atlas /dilep && \ 
    cmake ../source/DileptonReinterpretationProj && \
    make -j4
