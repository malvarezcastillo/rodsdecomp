if CheckGameFlag(646) == true and CheckGameFlag(696) == false then
  ChangeScript("/script/sub04/sub_0107p.lbn")
  return
elseif CheckGameFlag(646) == true then
  ChangeScript("/script/sub04/sub_0107b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 107 then
  ChangeScript("/script/sub04/sub_0107d.lbn")
  return
elseif CheckGameFlag(645) == true and CheckGameFlag(649) == true then
  ChangeScript("/script/sub04/sub_0107c.lbn")
  return
elseif CheckGameFlag(644) == true then
  ChangeScript("/script/sub04/sub_0107d.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0107e.lbn")
  return
end
