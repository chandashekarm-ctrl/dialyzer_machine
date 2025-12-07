
import 'package:flutter/material.dart';
import 'theme.dart';
import 'pages/home_page.dart';

void main() {
  runApp(const GKDialyzerApp());
}

class GKDialyzerApp extends StatelessWidget {
  const GKDialyzerApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'GK Dialyzer Controller',
      debugShowCheckedModeBanner: false,
      theme: AppTheme.light,
      home: const HomePage(),
    );
  }
}
