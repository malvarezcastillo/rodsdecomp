if CheckGameFlag(670) == true and CheckGameFlag(693) == true then
  ChangeScript("/script/sub04/sub_0092p.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 92 then
  ChangeScript("/script/sub04/sub_0092d.lbn")
  return
elseif CheckGameFlag(667) == true and (GetJobLevel(0) < 20 or GetJob(0) ~= 16) then
  ChangeScript("/script/sub04/sub_0092d.lbn")
  return
elseif CheckGameFlag(667) == true and CheckGameFlag(670) == true then
  ChangeScript("/script/sub04/sub_0092c.lbn")
  return
elseif CheckGameFlag(666) == true then
  ChangeScript("/script/sub04/sub_0092d.lbn")
  return
elseif CheckGameFlag(666) == false then
  ChangeScript("/script/sub04/sub_0092e.lbn")
  return
end
