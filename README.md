# BlockTypeSupportsBasicCommunication

Plugin of the engine of PySysLink with blocks that exchange variables with other programs. For now, it has an OPC UA server.

It is part of [PySysLink](https://github.com/PySysLink), an open source framework for the simulation of dynamic systems, and it is installed with [PySysLinkBaseBundle](https://github.com/PySysLink/PySysLinkBaseBundle). To use it, see the [installation](https://pysyslink.readthedocs.io/en/latest/installation.html) and the page of the [OPCUAServer block](https://pysyslink.readthedocs.io/en/latest/blocks/core_BasicBlocksCommunication/OPCUAServer.html).

This page is for the developers of this repository.

## How it works

- `ICommunicationChannel` is the interface of a protocol, with the variables that are read and written. `OPCUAServerChannel` implements it with open62541.
- `OPCUAServerSimulationBlock` creates the channel, and gives it to the `ReadValue` and `WriteValue` blocks that are connected to its output.

To add a protocol, write its channel and the block that creates it.

## Building and testing

The simplest way is to build all the components together, with [PySysLinkBaseBundle](https://github.com/PySysLink/PySysLinkBaseBundle#building-from-the-sources). To build only this one, PySysLinkBase has to be installed:

```sh
cmake -S . -B build
cmake --build build
sudo cmake --install build
```

It also needs open62541. The [Dockerfile](https://github.com/PySysLink/PySysLinkBaseBundle/blob/main/Dockerfile) of the bundle has the commands to build it as a static library, which is the one of the releases.

## License

[GNU General Public License, version 3](LICENSE), with the [PySysLink Plugin Exception](PLUGIN_EXCEPTION.md): the plugins that
add blocks to PySysLink can have any license, also a proprietary one.
