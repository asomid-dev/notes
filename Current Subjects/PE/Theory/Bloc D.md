# Bloc D
#pe #apunts #english #PARCIAL2 

## **1. Overview of Statistical Models**

Block D extends statistical inference by using **parametric statistical models** to quantify relationships between variables, evaluate predictive capacity, and implement models in **R**.

- **Response variable (**$Y$**)**: The target outcome being studied.
- **Assignable cause (**$X$**)**: The variable manipulated or assigned in experimental studies.
- **Covariates (**$Z$**)**: Observed background variables in real-world/observational data.
- **Random error (**$\varepsilon_i$**)**: Represents chance variability not explained by the model, typically assumed to follow a Normal distribution with mean $0$ and variance $\sigma^2$ ($\varepsilon_i \sim N(0, \sigma^2)$).

---
## **2. Linear Model Formulations and R Commands**

Statistical models break down into three primary cases in this course:

| Case / Scenario                            | Mathematical Model                                                        | Objective / Parameters                                 | R Command               |
| ------------------------------------------ | ------------------------------------------------------------------------- | ------------------------------------------------------ | ----------------------- |
| **1. Single Mean (**$\mu$**)**             | $Y_i = \mu + \varepsilon_i$                                               | Estimate population mean $\mu$                         | `lm(Y ~ 1)`             |
| **1b. Paired Difference (**$\mu_D$**)**    | $D_i = \mu_D + \varepsilon_i$ ($D = Y_1 - Y_2$)                           | Estimate mean difference $\mu_D$                       | `lm(D ~ 1)`             |
| **2. Independent Groups (**$\mu_j$**)**    | $Y_{ij} = \mu + \vartheta_j + \varepsilon_{ij}$                           | Estimate baseline $\mu$ and group shifts $\vartheta_j$ | `lm(Y ~ G)`             |
| **3. Simple & Multiple Linear Regression** | $Y_i = \beta_0 + \beta_1 X_{1i} + \dots + \beta_k X_{ki} + \varepsilon_i$ | Estimate intercept $\beta_0$ and slopes $\beta_k$      | `lm(Y ~ X1 + ... + Xk)` |

---
## **3. Interpreting R Model Outputs (`summary(lm(...))`)**

When inspecting an `lm()` output in R, the key components mean:

- **Estimate**: The point estimate for each parameter ($\hat{\beta}_0, \hat{\beta}_1, \hat{\vartheta}_j$).
    - **Intercept (**$\hat{\beta}_0$**)**: Expected value of $Y$ when all numeric predictors equal $0$ and categorical predictors are at their reference level.
    - **Slope (**$\hat{\beta}_k$**)**: Expected change in $Y$ for a 1-unit increase in $X_k$, keeping all other predictors constant.
- **Std. Error**: The standard error ($se$) used to construct confidence intervals ($\text{Estimate} \pm t_{df, 1-\alpha/2} \cdot se$).
- **t value** **&** **Pr(>|t|)**: The test statistic ($t = \frac{\text{Estimate}}{se}$) and p-value testing the null hypothesis $H_0: \beta_k = 0$.
- **Residual standard error**: The estimate of error dispersion ($\sigma$), reflecting unexplained residual variability.
- **Multiple R-squared** **(**$R^2$**)**: The proportion of total response variability explained by the model: $$R^2 = \frac{SQ_{\text{Explained}}}{SQ_{\text{Total}}} = 1 - \frac{SQ_{\text{Residual}}}{SQ_{\text{Total}}}$$ It ranges from $0$ to $1$ ($0\%$ to $100\%$).

---
## **4. Validation of Model Assumptions**

Linear models require verifying specific premises to ensure valid inference917:

1. **Independence**: Assumes random sampling917. Evaluated by plotting standardized residuals against observation order (`plot(rstandard(model), type="l")`) to check for non-random trends or sequential dependence1718.
2. **Normality of Residuals**: Verified graphically using a **Normal Q-Q plot** (`qqnorm(Y)` / `qqline(Y)`)9more_horiz. Residuals should align along the straight line1719.
3. **Homoscedasticity & Linearity**: Checked via **Residuals vs. Fitted values** plot (`plot(lm_model, 1)`) to ensure constant vertical scatter without funnels or non-linear patterns18.
4. **Data Transformations**: If assumptions (like constant variance or normality) fail, logarithmic or other mathematical transformations are applied to $Y$ or $X$ before fitting, and estimates are back-transformed (e.g., using $\exp()$) for final interpretation2021.

---

**5. Prediction vs. Explanation & Data Science Concepts**

- **Explanation (Theory-Driven)**: Focuses on understanding generative mechanisms, parameter significance ($p$-values), interpretability, and strict residual validation22.
- **Prediction (Data-Driven)**: Treats models as algorithms or "black boxes" where prediction accuracy and generalization error matter most, permitting correlated predictors22.
- **Unsupervised Learning**: Techniques like **Principal Component Analysis (PCA)** (`PCA()`) for dimension reduction and **Clustering** (`kmeans()`, `HCPC()`) for grouping observations523.
- **Train/Test Splitting & Overfitting**:
    - Large datasets are split into a **training set** (e.g., 70%) to fit the model and a **test set** (e.g., 30%) to evaluate generalization accuracy24.
    - **Overfitting** occurs when a complex model fits the training data extremely well but performs poorly on independent test data24.