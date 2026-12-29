if CheckGameFlag(988) == false and GetQuestID() == -1 then
  ChangeScript("/script/sub02/sub_0052e.lbn")
  return
else
  ChangeScript("/script/sub02/sub_0052d.lbn")
  return
end
