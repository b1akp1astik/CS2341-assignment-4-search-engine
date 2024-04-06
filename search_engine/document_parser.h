//query handler - parses words (parsing algorithm). has qp. acceses db

/*The document parser is responsible for the following tasks:
 Processing each news article in the corpus. The dataset contains one news article per file. Each 
document is in JSON format. Processing of an article involves the following steps:
 Removing stopwords from the articles. Stopwords are common words that appear in text but that 
provide little useful information with respect to the value of a document relative to a query
because of the commonality of the words. Example stop words include “a”, “the”, and “if”. One 
possible list of stop words to use for this project can be found at http://www.webconfs.com/stop-
 words.php . You may use other stop word lists you find online. 
 Stemming words. Stemming (https://en.wikipedia.org/wiki/Stemming) refers to removing certain
grammatical modifications to words. For instance, the stemmed version of “running” may be 
“run”. For this project, you may make use of any previously implemented stemming algorithm 
that you can find online. 
■ One such algorithm is the Porter Stemming algorithm. More information as well as 
implementations can be found at http://tartarus.org/~martin/PorterStemmer/ . 
■ Another option is http://www.oleandersolutions.com/stemming/stemming.html. 
■ C ++ implementation of Porter 2: https://bitbucket.org/smassung/porter2_stemmer/src . 
 Computing/maintaining information for relevancy ranking. You’ll have to design and implement some 
algorithm to determine how to rank the results that will be returned from the execution of a query. You can
make use of metadata provided, important words in the articles (look up term-frequency/inverse 
document frequency metric), and/or a combination of several metrics.*/