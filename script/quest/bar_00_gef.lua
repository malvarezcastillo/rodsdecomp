local local1 = 0
if GetQuestID() == 1 and GetItemNum(1, 0) >= 10 then
  OnGameFlag(920)
elseif GetQuestID() == 2 and GetItemNum(0, 0) >= 10 then
  OnGameFlag(921)
elseif GetQuestID() == 3 and GetItemNum(1, 4) >= 5 then
  OnGameFlag(922)
elseif GetQuestID() == 4 and GetItemNum(1, 37) >= 10 then
  OnGameFlag(923)
elseif GetQuestID() == 34 and GetItemNum(2, 32) >= 1 then
  OnGameFlag(924)
elseif GetQuestID() == 36 and CheckGameFlag(758) == true and CheckGameFlag(759) == true and CheckGameFlag(760) == true then
  OnGameFlag(761)
elseif GetQuestID() == 6 and GetItemNum(0, 10) >= 1 then
  OnGameFlag(925)
elseif GetQuestID() == 7 and GetItemNum(1, 2) >= 5 and GetItemNum(1, 3) >= 5 and GetItemNum(1, 17) >= 1 and GetItemNum(1, 28) >= 1 then
  OnGameFlag(926)
elseif GetQuestID() == 9 and CheckGameFlag(444) == true then
  OnGameFlag(927)
elseif GetQuestID() == 11 and GetItemNum(1, 6) >= 10 then
  OnGameFlag(928)
elseif GetQuestID() == 12 and GetItemNum(1, 21) >= 10 then
  OnGameFlag(929)
elseif GetQuestID() == 13 then
elseif GetQuestID() == 14 then
elseif GetQuestID() == 15 and GetItemNum(1, 28) >= 1 then
  OnGameFlag(930)
elseif GetQuestID() == 38 and GetItemNum(2, 6) >= 1 then
  OnGameFlag(788)
elseif GetQuestID() == 16 and GetItemNum(1, 12) >= 10 then
  OnGameFlag(932)
elseif GetQuestID() == 16 and GetItemNum(1, 16) >= 10 then
  OnGameFlag(932)
elseif GetQuestID() == 16 and GetItemNum(1, 11) >= 10 then
  OnGameFlag(932)
elseif GetQuestID() == 17 and GetItemNum(22, 9) >= 1 then
  OnGameFlag(933)
elseif GetQuestID() == 18 then
elseif GetQuestID() == 19 then
elseif GetQuestID() == 33 and GetItemNum(1, 9) >= 1 then
  OnGameFlag(934)
elseif GetQuestID() == 78 and GetItemNum(2, 1) >= 1 then
  OnGameFlag(1594)
elseif GetQuestID() == 26 then
  if CheckGameFlag(566) == true and GetItemNum(1, 9) >= 1 or CheckGameFlag(567) == true and GetItemNum(1, 13) >= 1 or CheckGameFlag(568) == true and GetItemNum(1, 19) >= 1 then
    OnGameFlag(564)
  end
elseif GetQuestID() == 27 then
elseif GetQuestID() == 28 then
elseif GetQuestID() == 29 and GetItemNum(1, 34) >= 1 then
  OnGameFlag(589)
elseif GetQuestID() == 30 then
end
if GetQuestID() == 7 and CheckGameFlag(472) == true then
  local1 = 1
elseif GetQuestID() == 9 and CheckGameFlag(473) == true then
  local1 = 1
elseif GetQuestID() == 79 and CheckGameFlag(476) == true then
  local1 = 1
end
UpdateOrderAble(0)
if GetQuestTown() == 5 then
  ChangeScript("/script/quest/bar_09.lbn")
  return
elseif GetQuestID() == -1 then
  ChangeScript("/script/quest/bar_01_gef.lbn")
  return
elseif local1 == 1 then
  ChangeScript("/script/quest/bar_12.lbn")
  return
elseif GetQuestResult() == -1 then
  ChangeScript("/script/quest/bar_03.lbn")
  return
elseif GetQuestTown() ~= 0 then
  ChangeScript("/script/quest/bar_08.lbn")
  return
elseif GetQuestTown() == 0 then
  ChangeScript("/script/quest/bar_02.lbn")
  return
end
