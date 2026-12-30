-- phpMyAdmin SQL Dump
-- version 5.2.3
-- https://www.phpmyadmin.net/
--
-- Host: localhost:3306
-- Generation Time: Dec 30, 2026 at 12:17 PM
-- Server version: 8.4.6
-- PHP Version: 8.6.1

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `server`
--

-- --------------------------------------------------------

--
-- Table structure for table `accounts`
--

CREATE TABLE `accounts` (
  `account_id` int NOT NULL,
  `name` varchar(24) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL,
  `hash` varchar(97) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL,
  `email` varchar(254) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL,
  `reg_ip` varchar(15) COLLATE utf8mb4_unicode_ci NOT NULL,
  `reg_date` varchar(10) COLLATE utf8mb4_unicode_ci NOT NULL,
  `reg_time` varchar(8) COLLATE utf8mb4_unicode_ci NOT NULL,
  `login_ip` varchar(15) COLLATE utf8mb4_unicode_ci NOT NULL,
  `login_date` varchar(10) COLLATE utf8mb4_unicode_ci NOT NULL,
  `login_time` varchar(8) COLLATE utf8mb4_unicode_ci NOT NULL,
  `sex` int NOT NULL,
  `race` int NOT NULL,
  `skin` int NOT NULL,
  `admin_level` int NOT NULL DEFAULT '0'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- --------------------------------------------------------

--
-- Table structure for table `admins`
--

CREATE TABLE `admins` (
  `admin_id` int NOT NULL,
  `account_id` int NOT NULL,
  `name` varchar(24) COLLATE utf8mb4_unicode_ci NOT NULL,
  `hash` varchar(97) COLLATE utf8mb4_unicode_ci NOT NULL,
  `grant_ip` varchar(15) COLLATE utf8mb4_unicode_ci NOT NULL,
  `grant_date` varchar(10) COLLATE utf8mb4_unicode_ci NOT NULL,
  `grant_time` varchar(8) COLLATE utf8mb4_unicode_ci NOT NULL,
  `login_ip` varchar(15) COLLATE utf8mb4_unicode_ci NOT NULL,
  `login_date` varchar(10) COLLATE utf8mb4_unicode_ci NOT NULL,
  `login_time` varchar(8) COLLATE utf8mb4_unicode_ci NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Indexes for dumped tables
--

--
-- Indexes for table `accounts`
--
ALTER TABLE `accounts`
  ADD PRIMARY KEY (`account_id`,`name`,`email`,`sex`,`race`,`skin`);

--
-- Indexes for table `admins`
--
ALTER TABLE `admins`
  ADD PRIMARY KEY (`admin_id`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `accounts`
--
ALTER TABLE `accounts`
  MODIFY `account_id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=26;

--
-- AUTO_INCREMENT for table `admins`
--
ALTER TABLE `admins`
  MODIFY `admin_id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=7;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
