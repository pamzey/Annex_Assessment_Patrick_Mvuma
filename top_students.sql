--
-- How to test the query:`
-- Open the terminal and make user your in the directory where this file is located. 
-- Then, run the following command to execute the SQL script:
-- mysql -u your_username -p < top_students.sql
-- Replace `your_username` with your actual MySQL username. You will be prompted to enter your password. 
-- After entering the password, the script will create the database, table, insert sample data, and display the top 3 students by score in descending order.

-- Create a test database and a table to store student information, including their scores. Then, insert some sample data and query the top 3 students by score in descending order.
CREATE DATABASE IF NOT EXISTS db_school;
USE db_school;
--
-- Table structure for table `tbl_students`
--

DROP TABLE IF EXISTS `tbl_students`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `tbl_students` (
  `id` int NOT NULL AUTO_INCREMENT,
  `name` varchar(255) NOT NULL,
  `score` FLOAT DEFAULT NULL,
  `date_created` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB AUTO_INCREMENT=10157 DEFAULT CHARSET=utf8mb3;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `tbl_students`
--

LOCK TABLES `tbl_students` WRITE;
/*!40000 ALTER TABLE `tbl_students` DISABLE KEYS */;
INSERT INTO `tbl_students` (`id`, `name`, `score`, `date_created`) 
   VALUES (1,"Bob",50.0,NOW()),
          (2,"John",65.5,NOW()),
          (3,"Harry",45.0,NOW()),
          (4,"Dick",85.0,NOW()),
          (5,"Dev",25.0,NOW()),
          (6,"Sid",98.0,NOW()),
          (7,"Tom",90.0,NOW()),
          (8,"Julia",70.5,NOW()),
          (9,"Erica",81.0,NOW()),
          (10,"Jerry",85.0,NOW());
UNLOCK TABLES;

--  Query to get top 3 students by score in descending order
--
SELECT id,name,score
FROM tbl_students
ORDER BY score DESC
LIMIT 3;

