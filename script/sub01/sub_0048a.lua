local local1 = 24
if CheckGameFlag(915) == true then
  ChangeScript("/script/sub01/sub_0048b.lbn")
  return
elseif CheckGameFlag(915) == false and GetQuestID() ~= -1 and GetQuestID() ~= 48 then
  ChangeScript("/script/sub01/sub_0048d.lbn")
  return
elseif CheckGameFlag(916) == true and CheckGameFlag(914) == false and CheckGameFlag(915) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 6 and GetJob(0) ~= 13 then
  ChangeScript("/script/sub01/sub_0048f.lbn")
  return
elseif CheckGameFlag(913) == true and CheckGameFlag(914) == false and CheckGameFlag(915) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 6 and GetJob(0) ~= 13 then
  ChangeScript("/script/sub01/sub_0048f.lbn")
  return
elseif CheckGameFlag(914) == true and CheckGameFlag(915) == false and GetJobLevel(0) < 20 and GetJob(0) ~= 6 and GetJob(0) ~= 13 then
  ChangeScript("/script/sub01/sub_0048d.lbn")
  return
elseif CheckGameFlag(914) == true and CheckGameFlag(915) == false and GetItemNum(1, local1) >= 1 then
  SubItem(1, local1, 1)
  ChangeScript("/script/sub01/sub_0048c.lbn")
  return
elseif CheckGameFlag(913) == true and CheckGameFlag(915) == false then
  ChangeScript("/script/sub01/sub_0048d.lbn")
  return
elseif GetGameProgress() >= 500 and CheckGameFlag(915) == false and GetJobLevel(0) >= 20 and GetJob(0) == 6 or GetJob(0) == 13 then
  ChangeScript("/script/sub01/sub_0048e.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0048f.lbn")
  return
end
