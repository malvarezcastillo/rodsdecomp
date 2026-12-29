local local1 = 18
local local2 = 24
local local3 = 29
local local4 = 34
if CheckGameFlag(618) == true and CheckGameFlag(687) == false then
  ChangeScript("/script/sub00/sub_0024p.lbn")
  return
elseif CheckGameFlag(616) == true and GetQuestID() ~= -1 and GetQuestID() ~= 24 then
  ChangeScript("/script/sub00/sub_0024d.lbn")
  return
elseif CheckGameFlag(619) == true and CheckGameFlag(617) == false and CheckGameFlag(618) == false and (GetJobLevel(0) < 40 and GetJob(0) == 6 or GetJob(0) ~= 6 and GetJob(0) ~= 13) then
  ChangeScript("/script/sub00/sub_0024d.lbn")
  return
elseif CheckGameFlag(616) == true and CheckGameFlag(617) == false and CheckGameFlag(618) == false and (GetJobLevel(0) < 40 and GetJob(0) == 6 or GetJob(0) ~= 6 and GetJob(0) ~= 13) then
  ChangeScript("/script/sub00/sub_0024b.lbn")
  return
elseif CheckGameFlag(617) == true and CheckGameFlag(618) == false and (GetJobLevel(0) < 40 and GetJob(0) == 6 or GetJob(0) ~= 6 and GetJob(0) ~= 13) then
  ChangeScript("/script/sub00/sub_0024d.lbn")
  return
elseif CheckGameFlag(617) == true and GetItemNum(1, local1) >= 1 and GetItemNum(1, local2) >= 1 and GetItemNum(1, local3) >= 1 and GetItemNum(1, local4) >= 1 then
  SubItem(1, local1, 1)
  SubItem(1, local2, 1)
  SubItem(1, local3, 1)
  SubItem(1, local4, 1)
  ChangeScript("/script/sub00/sub_0024c.lbn")
  return
elseif CheckGameFlag(616) == true then
  ChangeScript("/script/sub00/sub_0024d.lbn")
  return
elseif GetGameProgress() >= 700 and CheckGameFlag(616) == false and GetQuestID() == -1 and (GetJobLevel(0) >= 40 and GetJob(0) == 6 or GetJob(0) == 13) then
  ChangeScript("/script/sub00/sub_0024e.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0024b.lbn")
  return
end
