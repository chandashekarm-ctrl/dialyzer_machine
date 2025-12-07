import 'package:flutter/material.dart';
import 'package:flutter_bluetooth_serial/flutter_bluetooth_serial.dart';

import '../services/bluetooth_service.dart';

class BluetoothPage extends StatefulWidget {
  const BluetoothPage({super.key});

  @override
  State<BluetoothPage> createState() => _BluetoothPageState();
}

class _BluetoothPageState extends State<BluetoothPage> {
  final BluetoothService _bt = BluetoothService();

  List<BluetoothDevice> _devices = [];
  BluetoothDevice? _selectedDevice;
  bool _loadingDevices = true;
  bool _connecting = false;

  @override
  void initState() {
    super.initState();
    _loadDevices();
  }

  Future<void> _loadDevices() async {
    setState(() => _loadingDevices = true);
    final devices = await _bt.getBondedDevices();
    setState(() {
      _devices = devices;
      if (_devices.isNotEmpty) {
        _selectedDevice = _devices.first;
      }
      _loadingDevices = false;
    });
  }

  Future<void> _connect() async {
    if (_selectedDevice == null) return;
    setState(() => _connecting = true);
    try {
      await _bt.connect(_selectedDevice!);
      if (mounted) {
        ScaffoldMessenger.of(context).showSnackBar(
          SnackBar(
            content: Text('Connected to ${_selectedDevice!.name ?? 'device'}'),
          ),
        );
      }
    } catch (e) {
      if (mounted) {
        ScaffoldMessenger.of(context).showSnackBar(
          SnackBar(content: Text('Connection failed: $e')),
        );
      }
    } finally {
      if (mounted) setState(() => _connecting = false);
    }
  }

  Future<void> _disconnect() async {
    await _bt.disconnect();
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);

    return Scaffold(
      appBar: AppBar(
        title: const Text('Bluetooth Connection'),
      ),
      body: Padding(
        padding: const EdgeInsets.all(14.0),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text('Paired Devices',
                style: theme.textTheme.titleMedium
                    ?.copyWith(fontWeight: FontWeight.bold)),
            const SizedBox(height: 8),
            if (_loadingDevices)
              const Center(child: CircularProgressIndicator())
            else if (_devices.isEmpty)
              const Text(
                  'No paired devices found.\nPlease pair HC-05 in system settings.'),
            if (!_loadingDevices && _devices.isNotEmpty)
              Expanded(
                child: ListView.builder(
                  itemCount: _devices.length,
                  itemBuilder: (context, index) {
                    final d = _devices[index];
                    final selected = d == _selectedDevice;
                    return Card(
                      child: ListTile(
                        title: Text(d.name ?? 'Unknown'),
                        subtitle: Text(d.address),
                        trailing: selected
                            ? const Icon(Icons.check_circle, color: Colors.blue)
                            : null,
                        onTap: () {
                          setState(() => _selectedDevice = d);
                        },
                      ),
                    );
                  },
                ),
              ),
            const SizedBox(height: 10),
            StreamBuilder<bool>(
              stream: _bt.connectionStream,
              initialData: _bt.isConnected,
              builder: (context, snapshot) {
                final connected = snapshot.data ?? false;
                return Row(
                  children: [
                    Icon(
                      connected
                          ? Icons.bluetooth_connected
                          : Icons.bluetooth_disabled,
                      color: connected ? Colors.green : Colors.red,
                    ),
                    const SizedBox(width: 8),
                    Text(
                      connected ? 'Connected' : 'Not connected',
                      style: TextStyle(
                        color: connected ? Colors.green[700] : Colors.red[700],
                      ),
                    ),
                    const Spacer(),
                    if (connected)
                      ElevatedButton.icon(
                        onPressed: _disconnect,
                        icon: const Icon(Icons.link_off),
                        label: const Text('Disconnect'),
                        style: ElevatedButton.styleFrom(
                          backgroundColor: Colors.red,
                        ),
                      )
                    else
                      ElevatedButton.icon(
                        onPressed:
                        _connecting || _devices.isEmpty ? null : _connect,
                        icon: _connecting
                            ? const SizedBox(
                          width: 18,
                          height: 18,
                          child: CircularProgressIndicator(strokeWidth: 2),
                        )
                            : const Icon(Icons.link),
                        label: Text(_connecting ? 'Connecting...' : 'Connect'),
                      ),
                  ],
                );
              },
            ),
          ],
        ),
      ),
    );
  }
}
