if CheckGameFlag(611) == true and CheckGameFlag(686) == false then
  ChangeScript("/script/sub00/sub_0023p.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 23 then
  ChangeScript("/script/sub00/sub_0023d.lbn")
  return
elseif CheckGameFlag(612) == true and CheckGameFlag(610) == false and CheckGameFlag(611) == false and (GetJobLevel(0) < 40 and GetJob(0) == 3 or GetJob(0) ~= 3 and GetJob(0) ~= 10) then
  ChangeScript("/script/sub00/sub_0023b.lbn")
  return
elseif CheckGameFlag(609) == true and CheckGameFlag(610) == false and CheckGameFlag(611) == false and (GetJobLevel(0) < 40 and GetJob(0) == 3 or GetJob(0) ~= 3 and GetJob(0) ~= 10) then
  ChangeScript("/script/sub00/sub_0023b.lbn")
  return
elseif CheckGameFlag(610) == true and CheckGameFlag(611) == false and (GetJobLevel(0) < 40 and GetJob(0) == 3 or GetJob(0) ~= 3 and GetJob(0) ~= 10) then
  ChangeScript("/script/sub00/sub_0023d.lbn")
  return
elseif CheckGameFlag(610) == true and CheckGameFlag(613) == true then
  ChangeScript("/script/sub00/sub_0023c.lbn")
  return
elseif CheckGameFlag(609) == true then
  ChangeScript("/script/sub00/sub_0023d.lbn")
  return
elseif GetGameProgress() >= 700 and CheckGameFlag(609) == false and (GetJobLevel(0) >= 40 and GetJob(0) == 3 or GetJob(0) == 10) then
  ChangeScript("/script/sub00/sub_0023e.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0023b.lbn")
  return
end
