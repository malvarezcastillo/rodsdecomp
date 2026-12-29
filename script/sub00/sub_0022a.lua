if CheckGameFlag(604) == true and CheckGameFlag(685) == false then
  ChangeScript("/script/sub00/sub_0022p.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 22 then
  ChangeScript("/script/sub00/sub_0022d.lbn")
  return
elseif CheckGameFlag(605) == true and CheckGameFlag(603) == false and CheckGameFlag(604) == false and (GetJobLevel(0) < 40 and GetJob(0) == 5 or GetJob(0) ~= 5 and GetJob(0) ~= 12) then
  ChangeScript("/script/sub00/sub_0022b.lbn")
  return
elseif CheckGameFlag(602) == true and CheckGameFlag(603) == false and CheckGameFlag(604) == false and (GetJobLevel(0) < 40 and GetJob(0) == 5 or GetJob(0) ~= 5 and GetJob(0) ~= 12) then
  ChangeScript("/script/sub00/sub_0022b.lbn")
  return
elseif CheckGameFlag(603) == true and CheckGameFlag(604) == false and (GetJobLevel(0) < 40 and GetJob(0) == 5 or GetJob(0) ~= 5 and GetJob(0) ~= 12) then
  ChangeScript("/script/sub00/sub_0022d.lbn")
  return
elseif GetItemNum(22, 13) >= 1 then
  SubItem(22, 13, 1)
  ChangeScript("/script/sub00/sub_0022c.lbn")
  return
elseif CheckGameFlag(602) == true then
  ChangeScript("/script/sub00/sub_0022d.lbn")
  return
elseif GetGameProgress() >= 700 and CheckGameFlag(602) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 5 or GetJob(0) == 12) then
  ChangeScript("/script/sub00/sub_0022e.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0022b.lbn")
  return
end
