if GetGameProgress() == 407 and CheckGameFlag(28) == false then
  OnGameFlag(28)
elseif GetGameProgress() == 410 and CheckGameFlag(29) == false then
  OnGameFlag(29)
elseif GetGameProgress() == 503 and CheckGameFlag(17) == false and CheckGameFlag(30) == false then
  OnGameFlag(30)
elseif GetGameProgress() == 503 and CheckGameFlag(17) == false and CheckGameFlag(30) == true and CheckGameFlag(38) == true and CheckGameFlag(39) == false then
  OnGameFlag(39)
end
